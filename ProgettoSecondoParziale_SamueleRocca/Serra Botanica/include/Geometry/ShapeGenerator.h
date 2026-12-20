#pragma once
#include "MeshData.h"
class ShapeGenerator {
public:
    /**
     * @return Cubo centrato nell’origine con lato due e normali distinte per faccia.
     */
    static MeshData cube();
    /**
     * @param flatHalfSize Semidimensioni della zona pianeggiante lungo X e Z.
     * @return Mesh del terreno con normali e coordinate UV.
     *
     * Genera una griglia con rilievi oltre il rettangolo centrale.
     */
    static MeshData terrain(const glm::vec2& flatHalfSize);
    /**
     * @param slices Suddivisioni angolari, con un minimo di tre.
     * @param stacks Fasce tra i poli, con un minimo di due.
     * @return Sfera unitaria suddivisa in meridiani e paralleli.
     */
    static MeshData sphere(int slices=32, int stacks=16);
    /**
     * @param slices Suddivisioni angolari, con un minimo di tre.
     * @return Cilindro con asse Y, superficie laterale e due basi.
     */
    static MeshData cylinder(int slices=36);
    /**
     * @param slices Suddivisioni angolari, con un minimo di tre.
     * @return Mesh del vaso con parete interna ed esterna.
     *
     * Ruota il profilo del vaso attorno all’asse Y e chiude il fondo.
     */
    static MeshData pot(int slices=36);
    /**
     * @param slices Suddivisioni angolari, con un minimo di tre.
     * @return Superficie di rivoluzione dell’imbuto con estremità aperte.
     */
    static MeshData funnel(int slices=36);
    /**
     * @return Mesh della lama delle forbici da giardinaggio.
     */
    static MeshData blade();
    /**
     * @return Mesh della foglia con normali e coordinate UV.
     */
    static MeshData leaf();
    /**
     * @return Prisma sottile con base triangolare per le vetrate sotto il colmo.
     */
    static MeshData triangle();
};
