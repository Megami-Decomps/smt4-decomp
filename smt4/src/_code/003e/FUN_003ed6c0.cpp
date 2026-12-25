#include "classes/SceneCameraElement.h"

/* The camera module's state word pair and the flag/counter words that follow it. */
struct AsdCameraModuleState {
    explicit AsdCameraModuleState(s64 initialState) : state(initialState) {}
    /* 0x00 */ u32 work;
    /* 0x04 */ u32 table;
    /* 0x08 */ s64 state;
};
struct AsdCameraModuleCounters {
    AsdCameraModuleCounters(u32 first, u32 second) : first(first), second(second) {}
    u32 first;
    u32 second;
};
typedef char AsdCameraModuleStateSizeCheck[sizeof(AsdCameraModuleState) == 0x10 ? 1 : -1];
typedef char AsdCameraModuleCountersSizeCheck[sizeof(AsdCameraModuleCounters) == 8 ? 1 : -1];

/* A three-component scene camera vector (Apocalypse's FUN_0050f4c0 defines the same three). */
struct CameraVec3 {
    f32 x;
    f32 y;
    f32 z;
    CameraVec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};
typedef char CameraVec3SizeCheck[sizeof(CameraVec3) == 0xc ? 1 : -1];

AsdCameraModuleState g_asdCamera(-1);
AsdCameraModuleCounters g_asdCameraModuleCounters(0, 0);
/* The default scene camera's position, target and up vector: three objects of this file (retail forms each one's
 * address from the one before). */
CameraVec3 g_camPos(0.0f, 100.0f, 1280.0f);
CameraVec3 g_camTarget(0.0f, 0.0f, 0.0f);
CameraVec3 g_camUp(0.0f, 1.0f, 0.0f);
SceneCameraElementPair g_sceneCameraElements;
