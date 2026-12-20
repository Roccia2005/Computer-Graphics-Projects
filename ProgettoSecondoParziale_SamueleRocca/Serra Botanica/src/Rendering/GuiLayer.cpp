#include "GuiLayer.h"
#include "Camera.h"
#include "LightingSettings.h"
#include "VisitControls.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <initializer_list>
#include <string>
#include <utility>

namespace {
ImU32 lightColor(std::size_t index) {
    constexpr ImU32 palette[] = {IM_COL32(255, 207, 65, 255), IM_COL32(82, 226, 255, 255)};
    return palette[index % IM_ARRAYSIZE(palette)];
}

/**
 * @param key Codice del tasto GLFW.
 * @return Etichetta leggibile del tasto per la legenda dei comandi.
 */
std::string keyName(int key) {
    switch (key) {
        case GLFW_KEY_UP: return "Freccia su";
        case GLFW_KEY_DOWN: return u8"Freccia gi\u00f9";
        case GLFW_KEY_LEFT: return "Freccia sinistra";
        case GLFW_KEY_RIGHT: return "Freccia destra";
        case GLFW_KEY_ESCAPE: return "Esc";
        case GLFW_KEY_TAB: return "Tab";
    }
    if (key >= GLFW_KEY_A && key <= GLFW_KEY_Z)
        return std::string(1, static_cast<char>('A' + key - GLFW_KEY_A));
    const char* name = glfwGetKeyName(key, 0);
    return name ? std::string(name) : "Tasto " + std::to_string(key);
}

/**
 * @param binding Comando con tasto principale ed eventuale alternativa.
 * @return Etichette dei tasti associati al comando, separate da una barra.
 */
std::string bindingLabel(const VisitControls::KeyBinding& binding) {
    std::string label = keyName(binding.primary);
    if (binding.alternative) label += " / " + keyName(*binding.alternative);
    return label;
}

/**
 * @tparam Mode Tipo delle opzioni selezionabili.
 * @param label Titolo del gruppo di pulsanti.
 * @param selected Valore selezionato, aggiornato al clic.
 * @param options Coppie di valori ed etichette da visualizzare.
 *
 * Disegna opzioni mutuamente esclusive e conserva il valore scelto.
 */
template<typename Mode>
void radioGroup(const char* label, Mode& selected,
                std::initializer_list<std::pair<Mode, const char*>> options) {
    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    for (const auto& [value, name] : options) {
        ImGui::SameLine();
        if (ImGui::RadioButton(name, selected == value))
            selected = value;
    }
    ImGui::PopID();
}
}

GuiLayer::GuiLayer(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImFontConfig fontConfig;
    fontConfig.SizePixels = 19.0f;
    ImGui::GetIO().Fonts->AddFontDefault(&fontConfig);
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

GuiLayer::~GuiLayer() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GuiLayer::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GuiLayer::drawSettings(LightingSettings& lighting, bool skyboxAvailable) {
    if (ImGui::Begin("Impostazioni grafiche", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Checkbox("Wireframe", &wireframe_);
        ImGui::Checkbox("Texture 2D", &showTextures_);
        if (skyboxAvailable) {
            ImGui::Checkbox("Skybox", &showCubemap_);
        } else {
            ImGui::TextDisabled("Skybox non disponibile");
        }

        radioGroup("Shading", lighting.shading, {
            {ShadingMode::Flat, "Flat"},
            {ShadingMode::Gouraud, "Gouraud"},
            {ShadingMode::Phong, "Phong"}
        });
        radioGroup("Speculare", lighting.specular, {
            {SpecularModel::Phong, "Phong"},
            {SpecularModel::BlinnPhong, "Blinn-Phong"}
        });

        ImGui::Checkbox("Mostra posizione luci", &showLightMarkers_);
        for (std::size_t i = 0; i < lighting.lights.size(); ++i) {
            ImGui::PushID(static_cast<int>(i));
            ImGui::Separator();
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(lightColor(i)), "Luce %d", static_cast<int>(i + 1));
            auto& position = lighting.lights[i].position;
            ImGui::DragFloat("X", &position.x, 0.05f);
            ImGui::DragFloat("Y", &position.y, 0.05f);
            ImGui::DragFloat("Z", &position.z, 0.05f);
            ImGui::PopID();
        }

        ImGui::Text("%s / %s: torna alla visita", bindingLabel(VisitControls::settings).c_str(),
                    bindingLabel(VisitControls::escape).c_str());
    }
    ImGui::End();
}

void GuiLayer::drawLightMarkers(const LightingSettings& lighting, const Camera& camera, float aspect) const {
    if (!showLightMarkers_) return;

    const glm::mat4 viewProjection = camera.projection(aspect) * camera.view();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    constexpr ImU32 outline = IM_COL32(15, 20, 26, 235);
    for (std::size_t i = 0; i < lighting.lights.size(); ++i) {
        const glm::vec4 clip = viewProjection * glm::vec4(lighting.lights[i].position, 1.0f);
        if (clip.w <= 0.0f || clip.z < -clip.w || clip.z > clip.w) continue;

        const glm::vec2 ndc = glm::vec2(clip) / clip.w;
        if (glm::abs(ndc.x) > 1.0f || glm::abs(ndc.y) > 1.0f) continue;
        const ImVec2 point((1.0f + ndc.x) * size.x * 0.5f, (1.0f - ndc.y) * size.y * 0.5f);
        draw->AddCircleFilled(point, 9.0f, outline);
        draw->AddCircle(point, 7.0f, lightColor(i), 24, 2.0f);
        draw->AddCircleFilled(point, 2.5f, lightColor(i));

        const std::string label = "Luce " + std::to_string(i + 1);
        const ImVec2 text = ImGui::CalcTextSize(label.c_str());
        const float x = point.x + text.x + 18.0f < size.x ? point.x + 14.0f : point.x - text.x - 14.0f;
        const float y = glm::clamp(point.y - text.y * 0.5f, 3.0f, glm::max(3.0f, size.y - text.y - 3.0f));
        draw->AddRectFilled({x - 4, y - 2}, {x + text.x + 4, y + text.y + 2}, outline, 4.0f);
        draw->AddText({x, y}, lightColor(i), label.c_str());
    }
}

void GuiLayer::drawVisitControls() {
    const ImVec2 origin = ImGui::GetMainViewport()->WorkPos;
    ImGui::SetNextWindowPos(ImVec2(origin.x + 12.0f, origin.y + 12.0f));
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing;
    if (ImGui::Begin("Comandi visita", nullptr, flags)) {
        ImGui::Text("%s: avanza | %s: arretra", bindingLabel(VisitControls::forward).c_str(),
                    bindingLabel(VisitControls::backward).c_str());
        ImGui::Text("%s: sinistra | %s: destra", bindingLabel(VisitControls::left).c_str(),
                    bindingLabel(VisitControls::right).c_str());
        ImGui::TextUnformatted("Mouse: guarda");
        ImGui::Text("%s: abbassati / rialzati | %s: ripristina", bindingLabel(VisitControls::crouch).c_str(),
                    bindingLabel(VisitControls::reset).c_str());
        ImGui::Text("%s: impostazioni | %s: esci", bindingLabel(VisitControls::settings).c_str(),
                    bindingLabel(VisitControls::escape).c_str());
        ImGui::Separator();
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    }
    ImGui::End();
}

void GuiLayer::render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
