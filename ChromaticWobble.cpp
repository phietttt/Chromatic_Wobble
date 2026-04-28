#include "ChromaticWobble.h"
#include <math.h>

// GlobalSetup — called once when AE loads the plugin
static PF_Err GlobalSetup(PF_InData *in_data, PF_OutData *out_data)
{
    out_data->my_version = PF_VERSION(MAJOR_VERSION, MINOR_VERSION,
                                      BUG_VERSION, STAGE_VERSION, BUILD_VERSION);

    // Call AE to support 8-bpc and to work in pixel coordinates
    out_data->out_flags  = PF_OutFlag_DEEP_COLOR_AWARE;
    out_data->out_flags2 = PF_OutFlag2_NONE;

    return PF_Err_NONE;
}

// ParamsSetup — register sliders shown in Effect Controls
static PF_Err ParamsSetup(PF_InData *in_data, PF_OutData *out_data,
                           PF_ParamDef *params[], PF_LayerDef *output)
{
    PF_ParamDef def;

    // Amount slider (pixels)
    AEFX_CLR_STRUCT(def);
    PF_ADD_SLIDER("Amount", AMOUNT_MIN, AMOUNT_MAX, AMOUNT_MIN, AMOUNT_MAX,
                  AMOUNT_DEF, PARAM_AMOUNT);

    // Angle slider (degrees)
    AEFX_CLR_STRUCT(def);
    PF_ADD_SLIDER("Angle", ANGLE_MIN, ANGLE_MAX, ANGLE_MIN, ANGLE_MAX,
                  ANGLE_DEF, PARAM_ANGLE);

    out_data->num_params = PARAM_NUM;
    return PF_Err_NONE;

// Helper — reading a pixel, clamping to image bounds
static PF_Pixel* GetPixel(PF_EffectWorld *world, A_long x, A_long y)
{
    // Clamp x and y to valid range
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= world->width)  x = world->width  - 1;
    if (y >= world->height) y = world->height - 1;

    A_u_char *row = (A_u_char*)world->data + y * world->rowbytes;
    return (PF_Pixel*)row + x;
}

// Render — called once per frame
static PF_Err Render(PF_InData *in_data, PF_OutData *out_data,
                     PF_ParamDef *params[], PF_LayerDef *output)
{
    // Read user parameters
    A_long amount = params[PARAM_AMOUNT]->u.sd.value;
    A_long angle  = params[PARAM_ANGLE]->u.sd.value;

    // Convert angle to radians and compute x/y offsets
    double rad = angle * (3.14159265 / 180.0);
    A_long dx  = (A_long)(amount * cos(rad));
    A_long dy  = (A_long)(amount * sin(rad));

    PF_EffectWorld *input = &params[PARAM_INPUT]->u.ld;
    A_long width  = output->width;
    A_long height = output->height;

    for (A_long y = 0; y < height; ++y) {
        for (A_long x = 0; x < width; ++x) {

            // Source pixel (green channel stays in place)
            PF_Pixel *src  = GetPixel(input,  x,      y);
            // Red channel shifted one direction
            PF_Pixel *rsrc = GetPixel(input,  x + dx, y + dy);
            // Blue channel shifted the opposite direction
            PF_Pixel *bsrc = GetPixel(input,  x - dx, y - dy);

            // Write to output pixel
            A_u_char *row = (A_u_char*)output->data + y * output->rowbytes;
            PF_Pixel *out = (PF_Pixel*)row + x;

            out->alpha = src->alpha;
            out->red   = rsrc->red;
            out->green = src->green;
            out->blue  = bsrc->blue;
        }
    }

    return PF_Err_NONE;
}

// EffectMain — AE dispatches all commands here
DllExport PF_Err EffectMain(PF_Cmd cmd, PF_InData *in_data,
                             PF_OutData *out_data, PF_ParamDef *params[],
                             PF_LayerDef *output, void *extra)
{
    PF_Err err = PF_Err_NONE;

    switch (cmd) {
        case PF_Cmd_GLOBAL_SETUP:  err = GlobalSetup(in_data, out_data);                     break;
        case PF_Cmd_PARAMS_SETUP:  err = ParamsSetup(in_data, out_data, params, output);     break;
        case PF_Cmd_RENDER:        err = Render(in_data, out_data, params, output);           break;
        default: break;
    }

    return err;
}
