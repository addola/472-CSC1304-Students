#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h> // Header for dynamic loading functions

int main() {
    void *handle;
    void (*func_ptr)(void);
    char *error;

    printf("Dynamic loading example:\n");

    // Open the library file (libdynamic.so)
    handle = dlopen("./libdynamic.so", RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "%s\n", dlerror());
        exit(EXIT_FAILURE);
    }

    // Clear any existing errors
    dlerror();

    // Get the address of the "hello_dynamic" function
    func_ptr = (void (*)(void)) dlsym(handle, "hello_dynamic");
    error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "%s\n", error);
        dlclose(handle);
        exit(EXIT_FAILURE);
    }

    // Call the function via the function pointer
    func_ptr();

    // Close the library
    dlclose(handle);

    return 0;
}
