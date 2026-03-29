CC = gcc
CFLAGS = -Wall -g
# LDFLAGS for dynamic linking with libdl
DL_LIBS = -ldl

all: static_app dynamic_app

# --- Static Linking Targets ---

static_app: static_app.c libstatic.a
	$(CC) $(CFLAGS) -o static_app static_app.c -L. -lstatic

libstatic.a: static_lib.o
	ar rcs libstatic.a static_lib.o

static_lib.o: static_lib.c static_lib.h
	$(CC) $(CFLAGS) -c static_lib.c

run_static: static_app
	./static_app

# --- Dynamic Loading Targets ---

dynamic_app: dynamic_app.c libdynamic.so
	$(CC) $(CFLAGS) -o dynamic_app dynamic_app.c $(DL_LIBS)

libdynamic.so: dynamic_lib.o
	$(CC) $(CFLAGS) -shared -o libdynamic.so dynamic_lib.o

dynamic_lib.o: dynamic_lib.c dynamic_lib.h
	$(CC) $(CFLAGS) -fPIC -c dynamic_lib.c

run_dynamic: dynamic_app
	# Set LD_LIBRARY_PATH to find the shared library in the current directory
	LD_LIBRARY_PATH=. ./dynamic_app

# --- Cleanup Target ---

clean:
	rm -f *.o *.a *.so static_app dynamic_app
