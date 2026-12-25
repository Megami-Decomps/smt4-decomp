/* NON_MATCHING: 38 lines: retail forms the module's address (r3) right after the shader's constructor and the second
 * channel's from it; this build keeps the shader's and numbers the constants differently. The module's vtable and
 * destructor are DAT_00420a14 and FUN_0034dd48 in the image's symbols, and the shader's constructor is
 * nn_gr_CTR_Shader_Shader_sub_object. */
#include "common.h"

/* The shader file's path pointer, and the -1 the SDK's waiting-time header stores after it in every file. */
struct ShaderPathState {
    explicit ShaderPathState(s64 waitForever) : waitForever(waitForever) {}
    /* 0x00 */ u32 unk00[2];
    /* 0x08 */ s64 waitForever;
};
struct ShaderPathCounters {
    ShaderPathCounters(u32 first, u32 second) : first(first), second(second) {}
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
};

/* One texture channel's default state. */
struct ShaderChannelState {
    ShaderChannelState() : unk00(0), unk01(2), unk02(0xff), unk03(0xff), unk04(0) {}
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 unk08[2];
};
/* nn::gr::CTR::Shader with an out-of-line constructor, and the module's object around it. */
class Shader {
public:
    Shader();
    u8 unk00000[0x128e8];
};
class ShaderWithChannels : public Shader {
public:
    ShaderWithChannels() {}
    /* 0x128E8 */ ShaderChannelState first;
    /* 0x128F8 */ ShaderChannelState second;
};
class ShaderModuleObject {
public:
    ShaderModuleObject() : unk04(0) {}
    virtual ~ShaderModuleObject();
    /* 0x00004 */ u32 unk04;
    /* 0x00008 */ ShaderWithChannels shader;
};

extern "C" {

/* The file's static initialiser constructs these. */
ShaderPathState g_materialShaderPath(-1);
ShaderPathCounters DAT_00433dd0(0, 0);
ShaderModuleObject g_materialShader;

} /* extern "C" */
