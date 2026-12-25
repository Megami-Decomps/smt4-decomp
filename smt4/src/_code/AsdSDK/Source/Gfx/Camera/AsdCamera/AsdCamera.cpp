/* AsdSDK/Source/Gfx/Camera/AsdCamera.cpp: the camera manager (the cameras its process updates every frame, and the
 * two shown on the screens) and the scene's stereo camera pair. */
#include "gfx/CameraManager.h"
#include "classes/SceneCameraElement.h"
#include "code/Code0027.h"
#include "code/Code002c.h"
#include "nn/os/WaitTimeSpans.h"
#include "script/scrScriptProcess.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/AsdMemUtil.h"
#include "AsdSDK/Source/Sys/Kernel/AsdProcess.h"

struct CameraProjectionInitializationView {
    u8 enabled;
    u8 unk001[0x27];
    f32 fieldOfView;
    f32 nearClip;
    f32 farClip;
    f32 aspect;
    u8 unk038[0x70];
    f32 projection[16];
    f32 baseFrustum[16];
    u8 unk128[0x30];
    f32 transposedProjection[16];
    u8 unk198[0x308];
    u8 stereoCamera[0x68];
};
struct CameraChannelInitializationView {
    u32 owner;
    u32 frame;
    f32 frameStep;
    f32 timeScale;
    CameraDefaultVector target;
    CameraDefaultVector eye;
    CameraDefaultVector rotation;
    f32 nearClip;
    f32 farClip;
    union {
        ManagedCameraIV camera;
        CameraProjectionInitializationView projection;
    };
};
struct StereoCameraInitializationView {
    u8 enabled;
    u8 unk01[3];
    CameraChannelInitializationView channels[2];
};
typedef char CameraInitializationOffsets[
    sizeof(CameraProjectionInitializationView) == 0x508 &&
    sizeof(CameraChannelInitializationView) == 0x544 &&
    offsetof(CameraChannelInitializationView, camera) == 0x3C ? 1 : -1];

/* A scene camera vector with its default. */
struct CameraVec3 : CameraDefaultVector {
    CameraVec3(f32 x_, f32 y_, f32 z_)
    {
        x = x_;
        y = y_;
        z = z_;
    }
};

extern "C" {
extern const char DAT_004092c8[]; /* this file's name */
s32 asdCameraMatrixCacheUpdate(ManagedCameraIV *camera);
void cameraMatrixCacheReset(ManagedCameraIV *, s32);
void cameraMatrixCacheSetLookAt(ManagedCameraIV *, const CameraDefaultVector *, const CameraDefaultVector *, const CameraDefaultVector *);
void stereoCameraSetPerspective(ManagedCameraIV *, s32, f32, f32, f32, f32);
void mtx44Perspective(f32 *, f32, f32, f32, f32);
void nn_math_ARMv6_MTX44PivotC_FAST(f32 *, s32);
void nn_math_ARMv6_MTX44TransposeAsm(f32 *, const f32 *);
void nn_ulcd_CTR_StereoCamera_SetBaseFrustum(void *, const f32 *);
void asdCameraFreeWork(void);
s32 asdCameraTableRelease(void);
}

static u32 g_asdCameraJob = 0;
static CameraManagerWorkIV *g_asdCameraWork = NULL;
/* The default scene camera's position, target and up vector. */
CameraVec3 g_camPos(0.0f, 100.0f, 1280.0f);
CameraVec3 g_camTarget(0.0f, 0.0f, 0.0f);
CameraVec3 g_camUp(0.0f, 1.0f, 0.0f);
SceneCameraElementPair g_sceneCameraElements;

extern "C" {

/* NON_MATCHING: the end only: retail forms the two active cameras in r0/r1 (the build in r2/r3) and stores the three
 * stack arguments with one stm (the build with str + stm). */
/* Initializes the top and bottom screen cameras and starts their manager process. */
void FUN_00105cac(u32 priority)
{
    asdDebugTrace(DAT_004092c8, 635);
    CameraManagerWorkIV *work = (CameraManagerWorkIV *)asdMemAlloc(0x100, 0x100, 0, sizeof(CameraManagerWorkIV), 1);
    memClear(work, sizeof(CameraManagerWorkIV));
    g_asdCameraWork = work;
    cameraMatrixCacheReset(&work->cameras[0], 1);
    cameraMatrixCacheSetLookAt(&work->cameras[0], &g_camPos, &g_camTarget, &g_camUp);
    stereoCameraSetPerspective(&work->cameras[0], 1, 30.0f, 20.0f, 25600.0f, 400.0f / 240.0f);
    cameraMatrixCacheReset(&work->cameras[1], 1);
    cameraMatrixCacheSetLookAt(&work->cameras[1], &g_camPos, &g_camTarget, &g_camUp);
    stereoCameraSetPerspective(&work->cameras[1], 1, 30.0f, 20.0f, 25600.0f, 320.0f / 240.0f);
    work->active[0] = &work->cameras[0];
    work->active[1] = &work->cameras[1];
    g_asdCameraJob = asdProcessCreateSimple(reinterpret_cast<const s8 *>("CamManagerProc"), priority, 0, 0,
                                            reinterpret_cast<AsdProcUpdateFunc>(asdCameraTableRelease),
                                            reinterpret_cast<AsdProcFunc>(asdCameraFreeWork),
                                            reinterpret_cast<u32>(g_asdCameraWork));
}

/* Updates every registered camera, then the two active ones (the manager process's update). */
s32 asdCameraTableRelease(void)
{
    s32 i = 0;
    CameraManagerWorkIV *work = g_asdCameraWork;

    do {
        if (work->registered[i] != NULL) {
            asdCameraMatrixCacheUpdate(work->registered[i]);
        }
        i++;
    } while (i < 32);
    asdCameraMatrixCacheUpdate(work->active[0]);
    asdCameraMatrixCacheUpdate(work->active[1]);
    return 0;
}

/* Releases the camera work area. */
void asdCameraFreeWork(void)
{
    asdMemFree(g_asdCameraWork);
    g_asdCameraWork = NULL;
}

/* The bottom screen's camera. */
u32 FUN_00145e10(void)
{
    return reinterpret_cast<u32>(g_asdCameraWork->active[1]);
}

/* The camera of draw target `which` (2: the bottom screen). */
u32 asdCameraValueGet(int which)
{
    u32 value;

    if (which == 2) {
        value = reinterpret_cast<u32>(g_asdCameraWork->active[1]);
    } else {
        value = reinterpret_cast<u32>(g_asdCameraWork->active[0]);
    }
    return value;
}

/* Removes the first occurrence of a camera from the registry. */
void cameraRegistryRemove(ManagedCameraIV *camera)
{
    for (s32 index = 0; index < 32; ++index) {
        if (g_asdCameraWork->registered[index] == camera) {
            g_asdCameraWork->registered[index] = NULL;
            return;
        }
    }
}

/* The camera of screen `which` (0: the top one). */
u32 obj80Select(int which)
{
    u32 value;

    if (which == 0) {
        value = reinterpret_cast<u32>(g_asdCameraWork->active[0]);
    } else {
        value = reinterpret_cast<u32>(g_asdCameraWork->active[1]);
    }
    return value;
}

/* Shows the top screen through another camera. */
void FUN_00298d50(u32 value)
{
    g_asdCameraWork->active[0] = reinterpret_cast<ManagedCameraIV *>(value);
}

/* Makes the manager's own cameras the active ones again. */
void asdWorkAreaReset(void)
{
    CameraManagerWorkIV *work = g_asdCameraWork;
    ManagedCameraIV *second = &g_asdCameraWork->cameras[1];

    g_asdCameraWork->active[0] = &g_asdCameraWork->cameras[0];
    work->active[1] = second;
}

/* Registers a camera in the first free slot. */
void asdCameraRegister(void *camera)
{
    for (s32 index = 0; index < 32; index++) {
        if (g_asdCameraWork->registered[index] == NULL) {
            g_asdCameraWork->registered[index] = static_cast<ManagedCameraIV *>(camera);
            return;
        }
    }
}

/* The top screen's camera. */
u32 asdCameraGetSavedRenderPairs(void)
{
    return reinterpret_cast<u32>(g_asdCameraWork->active[0]);
}

/* NON_MATCHING: camera subobject pointer reuse, scalar/VFP paired transfers and saved register allocation differ. */
void asdCameraInitializeStereoChannels(u32 owner, u8 enabled, f32 frameStep)
{
    StereoCameraInitializationView &elements = reinterpret_cast<StereoCameraInitializationView &>(g_sceneCameraElements);
    elements.enabled = enabled;
    for (s32 i = 0; i < 2; ++i) {
        CameraChannelInitializationView *channel = &elements.channels[i];
        channel->owner = owner;
        channel->frame = 0;
        channel->target.z = 0.0f;
        channel->target.y = 0.0f;
        channel->frameStep = frameStep;
        channel->timeScale = frameStep * 3600.0f;
        channel->target.x = 0.0f;
        channel->rotation.z = 0.0f;
        channel->rotation.y = 0.0f;
        channel->rotation.x = -0.0872664601f;
        channel->nearClip = 20.0f;
        channel->farClip = 25600.0f;
        channel->eye = g_camPos;
        cameraMatrixCacheReset(&channel->camera, 1);
        cameraMatrixCacheSetLookAt(&channel->camera, &channel->eye, &channel->target, &g_camUp);
        channel->projection.fieldOfView = 18.267f;
        channel->projection.nearClip = channel->nearClip;
        channel->projection.farClip = channel->farClip;
        channel->projection.aspect = i == 0 ? 400.0f / 240.0f : 320.0f / 240.0f;
        mtx44Perspective(channel->projection.projection, 0.318819284f, channel->projection.aspect,
                     channel->projection.nearClip, channel->projection.farClip);
        nn_math_ARMv6_MTX44PivotC_FAST(channel->projection.projection, 1);
        nn_math_ARMv6_MTX44TransposeAsm(channel->projection.transposedProjection, channel->projection.projection);
        mtx44Perspective(channel->projection.baseFrustum, channel->projection.fieldOfView * 0.0174532924f,
                     channel->projection.aspect, channel->projection.nearClip, channel->projection.farClip);
        nn_math_ARMv6_MTX44PivotC_FAST(channel->projection.baseFrustum, 0);
        if (channel->projection.enabled)
            nn_ulcd_CTR_StereoCamera_SetBaseFrustum(channel->projection.stereoCamera, channel->projection.baseFrustum);
        g_asdCameraWork->active[i] = &channel->camera;
    }
}

} /* extern "C" */
