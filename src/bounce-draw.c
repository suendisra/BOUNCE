/**
  @file     bounce-draw.c
  @brief    Source file for OpenGL BOUNCE demo drawing
*/
#include "bounce.h"
#include "resource.h"

#include <util-mem.h>

#include <gph-pool.h>
#include <gph-std.h>

#include <ogl-mdl.h>
#include <ogl-shd.h>
#include <ogl-std.h>
#include <ogl-view.h>

#define CAMERA_Z            47.5f

#define CUBE_XYZ                2.75
#define CUBE_BEVEL              0.25
#define CUBE_BEVEL_STEPS        8

#define FONT_PATH           "C:/Windows/Fonts/Consola.ttf"
#define FONT_SIZE           32

enum COLORS
{
    COLOR_INVAL = -1,
    COLOR_BACK,
    COLOR_CUBE,
    COLOR_LAST
};

static SHADER   shader = NULL;
static VIEW     view = NULL;
static FONTOGL  font = NULL;
static CLRPOOL  colors = NULL;
static MODEL    cube = NULL;

// static prototypes
static void Camera(void);
static void DrawScene(void);
static BOOL Init3D(void);
static void Kill3D(void);

/* move camera to its set position */
static void Camera(void)
{
    MATRIX  *vs = ViewSpace(view);
    MATRIX  mat = identity;

    // automatically, dynamically move camera for user
    MatTranslate(0.0, 0.0, CAMERA_Z, &mat);
    MatMult(vs, &mat, vs);
    ShaderMatrix(shader, SHADER_PROJECTION, vs);
}

/* draw scene */
void Draw(void)
{
    VECTOR  pos = {0};

    // prepare the world scene
    ClearGL(PoolColor(COLOR_BACK, colors));
    ShaderLong(shader, SHADER_MODE, SHADER_MODE_DEFAULT);
    ViewSet(view);
    Camera();

    // draw the scene
    DrawScene();
    PresentGL();
}

static void DrawScene(void)
{
    ShaderColor(shader, SHADER_COLOR, PoolColor(COLOR_CUBE, colors));
    ShaderModel(shader, SHADER_MODEL, cube);
}

/* load or unload graphics */
BOOL Graphics(const BOOL load)
{
    BOOL    built = FALSE;
    BOOL    success = FALSE;

    if(load)
    {
        // start OpenGL and create the primary view
        if(OpenGL(wnd.handl, FALSE) && View(wnd.client, FALSE, &view))
        {
            // create a color pool and assign colors
            if(Pool(&colors))
            {
                PoolClear(colors);
                PoolAdd(GSKYBLUE, COLOR_BACK, colors);
                PoolAdd(GALPHA(GGRAY, ALPHA_OPAQUE), COLOR_CUBE, colors);
                if(FontOGL(FONT_PATH, FONT_SIZE, &font))
                {
                    if(Init3D())
                    {
                        // build, compile, run shader programs
                        built = Shader(SHADER_TYPE_FRAGMENT, IDR_SHD_FRAG, &shader);
                        built &= Shader(SHADER_TYPE_VERTEX, IDR_SHD_VERT, &shader);
                        if(built && ShaderBuild(TRUE, shader))
                        {
                            // prepare the scene
                            ShaderSet(shader);
                            ShaderDouble(shader, SHADER_LIGHT_PENETRATE, 1.0);
                            ShaderLong(shader, SHADER_COLOR_MODE, COLOR_MODE_UNIFORM);
                            success = TRUE;
                        }
                    }
                }
            }
        }
    }else{
        // destroy everything and exit
        Kill3D();
        PoolKill(&colors);
        ViewKill(&view);
        ShaderKill(&shader);
        success = KillGL();
    }

    return(success);
}

static BOOL Init3D(void)
{
    MODELGEN    gen = {0};
    BOOL        success = FALSE;

    // create a single cube to draw in multiple places
    Vec(CUBE_XYZ, CUBE_XYZ, CUBE_XYZ, VEC_W_PT, &gen.dims);
    gen.bevsteps = CUBE_BEVEL_STEPS;
    gen.bevel = CUBE_BEVEL;
    if(Cube(gen, &cube))
    {
        ModelMove(TRUE, origin, cube);
        success = TRUE;
    }

    return(success);
}

static void Kill3D(void)
{
    ModelKill(&cube);
}
