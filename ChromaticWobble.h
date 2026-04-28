#pragma once

#include "AEConfig.h"
#include "entry.h"
#include "AE_Effect.h"
#include "AE_EffectCB.h"
#include "AE_Macros.h"
#include "Param_Utils.h"
#include "AE_EffectCBSuites.h"
#include "String_Utils.h"
#include "AE_GeneralPlug.h"
#include "AEFX_ChannelDepthTpl.h"
#include "AEGP_SuiteHandler.h"

// Plugin info
#define PLUGIN_NAME     "Chromatic Wobble"
#define PLUGIN_MATCH    "CW_ChromaticWobble"
#define MAJOR_VERSION   1
#define MINOR_VERSION   0
#define BUG_VERSION     0
#define STAGE_VERSION   PF_Stage_DEVELOP
#define BUILD_VERSION   0

// Parameter indices
enum {
    PARAM_INPUT = 0,   // reserved — the source layer
    PARAM_AMOUNT,      // pixel offset magnitude
    PARAM_ANGLE,       // direction of the split
    PARAM_NUM          // total count
};

// Slider ranges
#define AMOUNT_MIN   0
#define AMOUNT_MAX   50
#define AMOUNT_DEF   10

#define ANGLE_MIN    0
#define ANGLE_MAX    360
#define ANGLE_DEF    0

// Entry point
extern "C" {
DllExport PF_Err EffectMain(
    PF_Cmd       cmd,
    PF_InData   *in_data,
    PF_OutData  *out_data,
    PF_ParamDef *params[],
    PF_LayerDef *output,
    void        *extra);
}
