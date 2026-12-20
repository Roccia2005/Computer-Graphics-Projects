# Serra botanica

Visita in prima persona di una fattoria con una serra botanica, realizzata in C++17 e OpenGL.

## PC di sviluppo e configurazione di riferimento

Il progetto è stato sviluppato e provato sul portatile HP OmniBook X Flip 16 con questa configurazione.

| Componente | Configurazione |
|---|---|
| Processore | Intel Core Ultra 5 226V |
| Grafica | Intel Arc 130V integrata |
| RAM | 16 GB |
| Sistema operativo | Windows 11 Home a 64 bit |

Questa è la configurazione hardware di riferimento su cui è stato verificato il funzionamento. Il requisito grafico minimo è un driver compatibile con **OpenGL 3.3 Core**. Non sono state determinate soglie minime per CPU e RAM. Per l'esecuzione ordinaria si consiglia la configurazione **Release | x64**.

## Requisiti e compilazione

1. Su Windows x64, installare Visual Studio 2022 con il carico di lavoro **Sviluppo di applicazioni desktop con C++**, il toolset MSVC v143 e un Windows SDK 10.x. Per eseguire la visita occorre un driver grafico che supporti OpenGL 3.3 Core.
2. Aprire `SerraBotanica.sln`. Dal menu contestuale della soluzione scegliere **Ripristina pacchetti NuGet** per ottenere GLM 1.0.3. GLFW, GLAD, Dear ImGui, Assimp e stb_image sono inclusi nella cartella `Serra Botanica/dependencies_GL_GLFW`.
3. Selezionare **Release** e **x64**, poi **Compila soluzione**. Il progetto copia la DLL di Assimp nella cartella dell’eseguibile.
4. Avviare con **Ctrl+F5**.

## Gestione delle risorse e degli errori (punto 7.3)

Il programma cerca `shaders/`, `textures/` e `models/` nella directory di lavoro. Visual Studio usa la cartella del progetto, quella che contiene `SerraBotanica.vcxproj`. Per avviare il programma da PowerShell, aprire il terminale in quella cartella ed eseguire `& ".\bin\Release\SerraBotanica.exe"`. L’interfaccia usa il font incorporato in Dear ImGui.

Il programma segnala gli errori nella console.

- Se la cartella degli shader manca o uno shader non si carica, non si compila o non si collega, il programma termina in modo controllato con codice di errore.
- Se una texture 2D non si carica, la superficie conserva il colore del materiale.
- Se una faccia della cubemap manca o ha dimensioni non valide, lo skybox viene disattivato e resta visibile il colore di sfondo.
- Se Assimp non riesce a importare un modello OBJ, la visita prosegue senza quel modello.

## Percorso della visita

1. La visita parte all'esterno. Il sentiero di terra battuta porta all'ingresso della serra.
2. Entrambe le porte della serra sono aperte. Si attraversano la sala fiorita con l'aiuola e la sala con gli scaffali di piante in vaso, poi si esce sul viale fiancheggiato da due filari di aranci.
3. Il viale raggiunge il cancelletto aperto del campo, che è l'unico accesso al recinto. Il sentiero prosegue tra due strisce coltivate, ciascuna con 12 piante di mais. Accanto alla staccionata ci sono il trattore e i fasci di paglia.

## Comandi della visita

| Comando | Azione |
|---|---|
| W / freccia su | Avanza |
| S / freccia giù | Arretra |
| A / freccia sinistra | Spostati a sinistra |
| D / freccia destra | Spostati a destra |
| Mouse | Orienta lo sguardo anche da fermo |
| E | Abbassa o rialza gradualmente la visuale. Una seconda pressione inverte la transizione. |
| R | Ripristina la posizione e lo sguardo iniziali e riporta la visuale all’altezza normale. |
| Tab | Apri o chiudi le impostazioni grafiche. A pannello aperto la visita è in pausa e il cursore è libero. |
| Esc | Chiudi il pannello se aperto. Durante la visita, esci dall’applicazione. |

Il movimento segue il piano del pavimento. Abbassarsi modifica l’altezza degli occhi e conserva lo stesso ingombro per le collisioni.

## Controlli di rendering

Nel pannello **Impostazioni grafiche** (`Tab`), **Wireframe** mostra gli spigoli dei triangoli, **Texture 2D** attiva o disattiva le mappe di colore delle superfici e **Skybox** controlla lo sfondo cubemap. Le texture 2D sono attive all'avvio. Disattivandole si vedono i colori dei materiali e le foglie mantengono il proprio contorno.

| Controllo | Effetto |
|---|---|
| **Luce 1** / **Luce 2** | I tre controlli X, Y e Z spostano indipendentemente ciascuna sorgente in coordinate mondo. Le sorgenti partono dai diffusori della sala fiorita e della sala con gli scaffali, rispettivamente. Entrambe illuminano verso il basso con un cono morbido e intensità decrescente con la distanza. I controlli spostano il cono mentre i supporti a soffitto restano fissi. |
| **Mostra posizione luci** | Mostra un indicatore numerato per ciascuna sorgente visibile sullo schermo. Gli indicatori seguono le coordinate impostate nella GUI. |
| **Shading** | Tre pulsanti radio per Flat, Gouraud e Phong. Flat usa una normale di faccia e calcola la luce per frammento. Gouraud calcola la luce ai vertici e interpola i contributi. Phong interpola e rinormalizza le normali e calcola la luce per frammento. |
| **Speculare** | Due pulsanti radio per Phong e Blinn–Phong, indipendenti dallo shading. Entrambi usano lo stesso valore di `shininess` del materiale. |

La serra e l'esterno ricevono una luce solare direzionale e un contributo ambientale più forte sulle superfici rivolte al cielo. Le due lampade aggiungono luce localmente nelle sale. Il controllo **Skybox** agisce sullo sfondo.

### Come confrontare luci, materiali e shading

Premere **Tab** e fare **Ctrl + clic** su ciascun valore X, Y o Z per digitarlo. Confermare con **Invio**. Per verificare l'indipendenza delle sorgenti, spostare una lampada per volta nella rispettiva sala. Per le prove qui sotto, lasciare **Luce 2** nella posizione iniziale e modificare solo **Luce 1**. Chiudere il pannello con **Tab** prima di usare **E** o di spostarsi. Per ogni confronto, scegliere prima la posizione della luce e l’inquadratura, poi riaprire il pannello e cambiare solo il parametro da confrontare.

| Prova | X | Y | Z | Cosa osservare |
|---|---:|---:|---:|---|
| Parete diffusiva | 2.70 | 1.40 | 6.05 | Dall'interno della prima sala, guardare il basamento opaco a destra della porta per chi entra. Con shading Phong, alternare i due modelli speculari. Il basamento ha specularità zero e conserva la stessa luminosità. |
| Flat, Gouraud e Phong | 3.30 | 1.17 | 3.90 | Abbassarsi con **E** e inquadrare il fianco del vaso descritto sotto. Tenere **Speculare** su Phong. Con Flat si vedono le facce, con Gouraud la luce è interpolata dai vertici e con Phong emerge una zona chiara al centro. |
| Phong e Blinn–Phong | 3.45 | 1.20 | 3.90 | Rialzarsi con **E** e guardare il vaso dall'alto. Fissare **Shading** su Phong e alternare solo **Speculare**. Con Blinn–Phong il riflesso sul bordo anteriore è più luminoso. |

Per le prove sul vaso, entrando nella sala fiorita raggiungere il banco sulla destra con quattro vasi blu. Scegliere quello più lontano dalla porta d'ingresso, accanto alla pianta a terra. Avvicinarsi frontalmente al banco fino al contatto e centrare il vaso. La ceramica ha coefficiente speculare 0,85 e `shininess` 28. Durante la visita, **R** ripristina posizione, orientamento e altezza della camera. Le luci conservano le coordinate impostate. Per riportare le luci a soffitto impostare **Luce 1** su (0, 4.05, 3.50) e **Luce 2** su (0, 4.05, -3.50).

## Modelli OBJ e crediti

I modelli di scena sono in `Serra Botanica/models/`. Ogni modello ha una cartella con l'OBJ, il materiale MTL e le texture. Quando si copia il progetto, conservare le cartelle `models/`, `textures/` e `shaders/` sotto `Serra Botanica/`.

- **Corn Plant** — Grab3D, CC0 1.0 Universal. [Pagina del modello](https://grab3d.com/models/nature/corn-plant/)
- **Potted Plant 02** — Rico Cilliers / Poly Haven, CC0 1.0 Universal. [Pagina del modello](https://polyhaven.com/a/potted_plant_02)
- **Street Rat** — Sean Buckley / Poly Haven, CC0 1.0 Universal. [Pagina del modello](https://polyhaven.com/a/street_rat)
- **Trattore** — Grab3D, CC0 1.0 Universal. [Licenza](Serra%20Botanica/models/tractor/LICENSE.txt)
- **Fasci di paglia** (*Plant Fiber Bundle*) — Grab3D, CC0 1.0 Universal. [Licenza](Serra%20Botanica/models/plant-fiber-bundle/LICENSE.txt)

## Provenienza delle texture (punto 9.2)

- **Skybox** (`textures/skybox/px.png`, `nx.png`, `py.png`, `ny.png`, `pz.png`, `nz.png`). Le sei facce provengono da *Clouds Skybox 1* di Luke.RUSTLTD e sono state convertite da BMP a PNG e orientate per la cubemap. [Fonte su OpenGameArt](https://opengameart.org/content/clouds-skybox-1) · [CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/)
- **`farm_soil_diff_1k.jpg`**. Mappa colore 1K di *Farm Soil*, di Amal Kumar, usata per le strisce coltivate del campo. [Fonte su Poly Haven](https://polyhaven.com/a/farm_soil) · [CC0 1.0 Universal](https://polyhaven.com/license)
- **`gravelly_sand_diff_2k.jpg`**. Mappa colore 2K di *Gravelly Sand*, di Dario Barresi, usata per i sentieri di terra battuta. [Fonte su Poly Haven](https://polyhaven.com/a/gravelly_sand) · [CC0 1.0 Universal](https://polyhaven.com/license)

La [texture del prato](Serra%20Botanica/textures/prato-verde.png) è stata generata con ImageGen.
