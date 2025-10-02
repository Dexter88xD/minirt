#include "minirt.h"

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
	printf("\n");
	print_vec_test("vec_sub", (t_vec3){3, 3, 3}, vec_sub(b, a));
	printf("\n");
	print_vec_test("vec_scale", (t_vec3){2, 4, 6}, vec_scale(a, 2));
	printf("\n");
	print_scalar_test("vec_dot (orthogonal)", 0, vec_dot((t_vec3){1, 0, 0}, (t_vec3){0, 1, 0}));
	printf("\n");
	print_scalar_test("vec_dot (parallel)", 1, vec_dot((t_vec3){1, 0, 0}, (t_vec3){1, 0, 0}));
	printf("\n");
	print_vec_test("vec_cross", (t_vec3){0, 0, 1}, vec_cross((t_vec3){1, 0, 0}, (t_vec3){0, 1, 0}));
	printf("\n");
	print_scalar_test("vec_len", 5, vec_len((t_vec3){3, 4, 0}));
	printf("\n");
	print_vec_test("vec_norm", (t_vec3){0.6, 0.8, 0}, vec_norm((t_vec3){3, 4, 0}));
	printf("\n");
	print_color_test("color_add", (t_color){1.5, 0.3, 1.6}, color_add(c1, c2));
	printf("\n");
	print_color_test("color_scale", (t_color){0.6, 1.0, 1.8}, color_scale(c2, 2.0));
	printf("\n");
	print_color_test("color_clamp", (t_color){1.0, 0.0, 0.7}, color_clamp(c1));
}