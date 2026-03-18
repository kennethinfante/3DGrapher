#include <stdlib.h>
#include <gint/display.h>
#include <gint/keyboard.h>

static void oom_error(unsigned int size) {
	dclear(C_WHITE);
	dprint(1, 1, C_BLACK, "Out of memory!");
	dprint(1, 12, C_BLACK, "Requested: %u", size);
	dupdate();
	getkey();
}

void *operator new(unsigned int size) {
	void *p = malloc(size);
	if(!p) oom_error(size);
	return p;
}

void *operator new[](unsigned int size) {
	void *p = malloc(size);
	if(!p) oom_error(size);
	return p;
}

void operator delete(void *ptr) noexcept {
	free(ptr);
}

void operator delete[](void *ptr) noexcept {
	free(ptr);
}

void operator delete(void *ptr, unsigned int) noexcept {
	free(ptr);
}

void operator delete[](void *ptr, unsigned int) noexcept {
	free(ptr);
}

extern "C" void __cxa_throw_bad_array_new_length() {
	dclear(C_WHITE);
	dtext(1, 1, C_BLACK, "bad array new length");
	dupdate();
	getkey();
	while(1) {}
}

extern "C" void __cxa_pure_virtual() {
	while(1) {}
}

// Guards for static local variable initialization (no threads on calculator)
extern "C" int __cxa_guard_acquire(int *guard) {
	if (*guard) return 0; // already initialized
	return 1; // needs initialization
}

extern "C" void __cxa_guard_release(int *guard) {
	*guard = 1; // mark as initialized
}

extern "C" void __cxa_guard_abort(int *guard) {
	(void)guard;
}
