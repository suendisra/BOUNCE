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

#define BALL_XYZ            4.0
#define BALL_BEVEL_STEPS    32

#define CAMERA_SPEED        1.25e-4
#define CAMERA_Z            -47.5f

#define CUBE_ALPHA          0.45
#define CUBE_XYZ            25.0
#define CUBE_BEVEL          1.0
#define CUBE_BEVEL_STEPS    32

#define FONT_PATH           "C:/Windows/Fonts/Consola.ttf"
#define FONT_SIZE           32

#define PLANE_SIZE          150.0
#define PLANE_X             0.0
#define PLANE_Y             -14.0
#define PLANE_Z             0.0

enum COLORS
{
    COLOR_INVAL = -1,
    COLOR_BACK,
    COLOR_CUBE,
    COLOR_PLANE,
    COLOR_BALL,
    COLOR_LAST
};

static SHADER   shader = NULL;
static VIEW     view = NULL;
static FONTOGL  font = NULL;
static CLRPOOL  colors = NULL;
static MODEL    plane = NULL;
static MODEL    cube = NULL;
static MODEL    ball = NULL;
static double   vtheta = 0.0;

// static prototypes
static void Camera(void);
static void DrawScene(void);
static BOOL Init2D(void);
static BOOL Init3D(void);
static BOOL InitColors(void);
static BOOL InitShader(void);
static void Kill2D(void);
static void Kill3D(void);

/* move camera to its set position */
static void Camera(void)
{
    MATRIX  *vs = ViewSpace(view);
    MATRIX  mat = identity;

    // automatically, dynamically move camera for user
    MatRotate(axes[AXIS_Y], vtheta, &mat);
    MatTranslate(0.0, 0.0, CAMERA_Z, &mat);
    MatMult(vs, &mat, vs);
    ShaderMatrix(shader, SHADER_PROJECTION, vs);

    vtheta += CAMERA_SPEED;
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
    // draw the plane
    ShaderColor(shader, SHADER_COLOR, PoolColor(COLOR_PLANE, colors));
    ShaderModel(shader, SHADER_MODEL, plane);

    // draw the balls
    ShaderColor(shader, SHADER_COLOR, PoolColor(COLOR_BALL, colors));
    ShaderModel(shader, SHADER_MODEL, ball);

    // draw the cube
    Blend(TRUE);
    ShaderColor(shader, SHADER_COLOR, PoolColor(COLOR_CUBE, colors));
    ShaderModel(shader, SHADER_MODEL, cube);
    Blend(FALSE);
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
            if(FontOGL(FONT_PATH, FONT_SIZE, &font))
            {
                if(Init2D() && Init3D())
                {
                    success = InitShader();
                }
            }
        }
    }else{
        // destroy everything and exit
        Kill3D();
        Kill2D();
        ViewKill(&view);
        ShaderKill(&shader);
        success = KillGL();
    }

    return(success);
}

static BOOL Init2D(void)
{
    return(InitColors());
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
        // set up the planar board for the game
        MemClear(&gen, sizeof(gen));
        Vec(PLANE_X, PLANE_Y, PLANE_Z, VEC_W_PT, &gen.center);
        Vec(PLANE_SIZE, PLANE_SIZE, EPSILON, VEC_W_PT, &gen.dims);
        if(Plane(gen, &plane))
        {
            ModelRotate(ModelAxis(plane, AXIS_X), HALFPI, plane);

            // toss in all the balls!
            MemClear(&gen, sizeof(gen));
            Vec(BALL_XYZ, BALL_XYZ, BALL_XYZ, VEC_W_PT, &gen.dims);
            gen.ax1steps = BALL_BEVEL_STEPS;
            gen.ax2steps = BALL_BEVEL_STEPS;
            if(Ellipsoid(gen, &ball))
            {
                success = TRUE;
            }
        }
    }

    return(success);
}

static BOOL InitColors(void)
{
    BOOL success = FALSE;

    success = Pool(&colors);
    if(success)
    {
        success &= PoolClear(colors);
        success &= PoolAdd(GSKYBLUE, COLOR_BACK, colors);
        success &= PoolAdd(GALPHA(GGRAY, CUBE_ALPHA), COLOR_CUBE, colors);
        success &= PoolAdd(GALPHA(GBROWN, ALPHA_OPAQUE), COLOR_PLANE, colors);
        success &= PoolAdd(GALPHA(GORANGE, ALPHA_OPAQUE), COLOR_BALL, colors);
    }

    return(success);
}

static BOOL InitShader(void)
{
    BOOL    built = FALSE;

    // build, compile, run shader programs
    built = Shader(SHADER_TYPE_FRAGMENT, IDR_SHD_FRAG, &shader);
    built &= Shader(SHADER_TYPE_VERTEX, IDR_SHD_VERT, &shader);
    if(built && ShaderBuild(TRUE, shader))
    {
        // prepare the scene
        ShaderSet(shader);
        ShaderDouble(shader, SHADER_LIGHT_PENETRATE, 1.0);
        ShaderLong(shader, SHADER_COLOR_MODE, COLOR_MODE_UNIFORM);
    }

    return(built);
}

static void Kill2D(void)
{
    PoolKill(&colors);
}

static void Kill3D(void)
{
    ModelKill(&ball);
    ModelKill(&plane);
    ModelKill(&cube);
}
