int main();

extern "C" void _start() {
	int result = main();

	asm volatile(
		"syscall"
		:
		: "a"(60L), "D"((long)result)
		: "rcx", "r11", "memory"
	);

	__builtin_unreachable();
}