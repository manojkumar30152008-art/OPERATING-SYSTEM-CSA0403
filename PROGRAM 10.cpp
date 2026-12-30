#include <stdio.h>

__declspec(dllexport)
double area_circle(double r) {
	return 3.14159 * r * r;
}

__declspec(dllexport)
double area_square(double s) {
	return s * s;
}

#include <stdio.h>
#include <windows.h>

int main() {
	HINSTANCE handle;
	double (*fn)(double);

	const char *name[2] = {
		"area_circle",
		"area_square"
	};

	handle = LoadLibrary("shapes.dll");

	if (handle == NULL) {
		printf("Library loading failed!\n");
		return 1;
	}

	printf("Library shapes.dll loaded at run time\n");

	for (int i = 0; i < 2; i++) {
		fn = (double (*)(double))
		     GetProcAddress(handle, name[i]);

		if (fn != NULL) {
			printf("%s(5.0) = %.2f\n",
			       name[i], fn(5.0));
		} else {
			printf("Function not found: %s\n", name[i]);
		}
	}

	FreeLibrary(handle);

	printf("Library unloaded successfully\n");

	return 0;
}
