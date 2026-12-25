/* NON_MATCHING: the cell coordinates take other registers and retail stores z/x of the pose with one
 * vstmia. */
#include "shard/W5_W5Match7_SceneState.h"
#include "map/LmapViewGlobals.h"
#include "gamedata/MapSaveBlockA.h"
#include "map/MapSceneAccess.h"

extern "C" {
/* For spawn points from 100 up, places the map camera at the maze's second cell, facing the open
 * neighbor cell. */
void FUN_002eed9c(void)
{
    MapSaveBlockA *flags = gameFlagsGetBlock();
    f32 heading = 0.0f;
    if (lmapGetSpawnIndex() >= 100) {
        const MapCell *cell = &flags->grid.cells[flags->maze.secondZ][flags->maze.secondX];
        f32 x = flags->maze.secondX * 700.0f + 350.0f;
        f32 z = flags->maze.secondZ * 700.0f + 350.0f;
        LmapSceneA *scene = g_lmapScene;
        scene->pose.position.x = x;
        scene->pose.position.y = 0.0f;
        scene->pose.position.z = z;
        scene->pose.targetPosition.x = x;
        scene->pose.targetPosition.y = 0.0f;
        scene->pose.targetPosition.z = z;
        if (cell[-15].state == 2)
            heading = 180.0f;
        if (cell[15].state == 2)
            heading = 0.0f;
        if (cell[-1].state == 2)
            heading = 270.0f;
        if (cell[1].state == 2)
            heading = 90.0f;
        scene->pose.heading = heading;
        scene->pose.targetHeading = heading;
        g_lmapView->heading = heading;
    }
}

} /* extern "C" */
