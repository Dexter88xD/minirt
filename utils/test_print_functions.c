#include "minirt.h"

/*TESTING MATH OPERATIONS**************************************************************************/

// --- Helper print functions ---
void	print_vec_test(char *name, t_vec3 expected, t_vec3 actual)
{
	printf("%s: expected outcome: (%.2f, %.2f, %.2f), my outcome: (%.2f, %.2f, %.2f)\n", name, expected.x, expected.y, expected.z, actual.x, actual.y, actual.z);
}

void	print_scalar_test(char *name, double expected, double actual)
{
	printf("%s: expected outcome: %.2f, my outcome: %.2f\n", name, expected, actual);
}

void	print_color_test(char *name, t_color expected, t_color actual)
{
	printf("%s: expected outcome: (%.2f, %.2f, %.2f), my outcome: (%.2f, %.2f, %.2f)\n", name, expected.r, expected.g, expected.b, actual.r, actual.g, actual.b);
}

// --- Main test suite ---
void	test_math_utils(void)
{
	t_vec3 a = {1, 2, 3};
	t_vec3 b = {4, 5, 6};
	t_color c1 = {1.2, -0.2, 0.7};
	t_color c2 = {0.3, 0.5, 0.9};

	print_vec_test("vec_add", (t_vec3){5, 7, 9}, vec_add(a, b));
	print_vec_test("vec_sub", (t_vec3){3, 3, 3}, vec_sub(b, a));
	print_vec_test("vec_scale", (t_vec3){2, 4, 6}, vec_scale(a, 2));
	print_scalar_test("vec_dot (orthogonal)", 0, vec_dot((t_vec3){1, 0, 0}, (t_vec3){0, 1, 0}));
	print_scalar_test("vec_dot (parallel)", 1, vec_dot((t_vec3){1, 0, 0}, (t_vec3){1, 0, 0}));
	print_vec_test("vec_cross", (t_vec3){0, 0, 1}, vec_cross((t_vec3){1, 0, 0}, (t_vec3){0, 1, 0}));
	print_scalar_test("vec_len", 5, vec_len((t_vec3){3, 4, 0}));
	print_vec_test("vec_norm", (t_vec3){0.6, 0.8, 0}, vec_norm((t_vec3){3, 4, 0}));
	print_color_test("color_add", (t_color){1.5, 0.3, 1.6}, color_add(c1, c2));
	print_color_test("color_scale", (t_color){0.6, 1.0, 1.8}, color_scale(c2, 2.0));
	print_color_test("color_clamp", (t_color){1.0, 0.0, 0.7}, color_clamp(c1));
}

/*TESTING INIT SCENE AND SET CAMERA BASIS**************************************************************************/
void test_init_scene(void)
{
    t_scene scene;
    t_view  view;
    t_sphere sphere;
    double diameter = 2.0;

    // Hardcode test input
    view.width = 800;
    view.height = 600;

    scene.camera.pos = (t_vec3){0, 0, 0};
    scene.camera.dir = (t_vec3){0, 0, -1};
    scene.camera.fov = 90.0; // degrees

    sphere.center = (t_vec3){0, 0, -5};
    sphere.radius = diameter / 2.0;

    // Call scene initialization
    init_scene(&scene, &view);

    // Expected values
    double expected_aspect = (double)view.width / (double)view.height;
    double expected_scale  = tan((scene.camera.fov * M_PI / 180.0) / 2.0);
    double expected_radius = diameter / 2.0;

    // Comparison tolerance
    double eps = 1e-6;

    // Check aspect
    if (fabs(view.aspect - expected_aspect) < eps)
        printf("Aspect test: PASS\n");
    else
        printf("Aspect test: FAIL (expected %f, got %f)\n", expected_aspect, view.aspect);

    // Check scale
    if (fabs(view.scale - expected_scale) < eps)
        printf("Scale test: PASS\n");
    else
        printf("Scale test: FAIL (expected %f, got %f)\n", expected_scale, view.scale);

    // Check radius
    if (fabs(sphere.radius - expected_radius) < eps)
        printf("Radius test: PASS\n");
    else
        printf("Radius test: FAIL (expected %f, got %f)\n", expected_radius, sphere.radius);

    // Optional: check camera basis vectors are orthonormal
    double dot_u_v = vec_dot(scene.camera.basis.u, scene.camera.basis.v);
    double dot_u_w = vec_dot(scene.camera.basis.u, scene.camera.basis.w);
    double dot_v_w = vec_dot(scene.camera.basis.v, scene.camera.basis.w);

    if (fabs(dot_u_v) < eps && fabs(dot_u_w) < eps && fabs(dot_v_w) < eps)
        printf("Camera basis orthogonality: PASS\n");
    else
        printf("Camera basis orthogonality: FAIL\n");

    printf("Camera basis u: (%f, %f, %f)\n", scene.camera.basis.u.x, scene.camera.basis.u.y, scene.camera.basis.u.z);
    printf("Camera basis v: (%f, %f, %f)\n", scene.camera.basis.v.x, scene.camera.basis.v.y, scene.camera.basis.v.z);
    printf("Camera basis w: (%f, %f, %f)\n", scene.camera.basis.w.x, scene.camera.basis.w.y, scene.camera.basis.w.z);
}


/*TESTING OUTPUTING RAYS**************************************************************************/
#include "minirt.h"
#include <stdio.h>
#include <math.h>

void test_ray_generation(void)
{
    t_camera cam;
    t_view view;
    t_scene scene;
    t_ray ray;

    // Camera at origin, looking along negative Z
    cam.pos = (t_vec3){0, 0, 0};
    cam.basis.u = (t_vec3){1, 0, 0};
    cam.basis.v = (t_vec3){0, 1, 0};
    cam.basis.w = (t_vec3){0, 0, -1};

    // View settings
    view.width = 800;
    view.height = 600;
    view.aspect = (float)view.width / view.height;
    view.scale = tanf((90.0f / 2.0f) * M_PI / 180.0f); // FOV 90°

    scene.camera = cam;

    // Test a few pixels
    int test_pixels[5][2] = {
        {0, 0},        // top-left
        {799, 0},      // top-right
        {0, 599},      // bottom-left
        {799, 599},    // bottom-right
        {400, 300}     // center
    };

    for (int i = 0; i < 5; i++)
    {
        int px = test_pixels[i][0];
        int py = test_pixels[i][1];
        ray = ray_from_camera(px, py, &scene, &view);

        printf("Pixel (%d,%d):\n", px, py);
        printf("  Ray origin: (%f, %f, %f)\n", ray.orig.x, ray.orig.y, ray.orig.z);
        printf("  Ray dir   : (%f, %f, %f)\n", ray.dir.x, ray.dir.y, ray.dir.z);
        printf("-------------------------\n");
    }
}
