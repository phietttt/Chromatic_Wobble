// ChromaticWobble.r
// PiPL (Plug-in Property List) — After Effects to register the plugin.
#include "AEConfig.h"
#include "AE_EffectVers.h"
resource 'PiPL' (16000) {
    {
        Kind { AEEffect },
        Name { "Chromatic Wobble" },
        Category { "Stylize" },          // appears under Effect > Stylize in AE

#ifdef AE_OS_WIN
        CodeWin64X86 { "EffectMain" },
#else
        CodeMacIntel64 { "EffectMain" },
        CodeMacARM64   { "EffectMain" },
#endif

        AE_PiPL_Version { 2, 0 },
        AE_Effect_Spec_Version { PF_PLUG_IN_VERSION, PF_PLUG_IN_SUBVERS },
        AE_Effect_Version {
            MAJOR_VERSION, MINOR_VERSION, BUG_VERSION,
            STAGE_VERSION, BUILD_VERSION
        },
        AE_Effect_Info_Flags { 0 },
        AE_Effect_Global_OutFlags  { 0x00000000 },
        AE_Effect_Global_OutFlags2 { 0x00000000 },
        AE_Effect_Match_Name { "CW_ChromaticWobble" },
        AE_Reserved_Info { 0 }
    }
};
