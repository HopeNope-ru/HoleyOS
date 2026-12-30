extern char boot_stack_top[];
extern char boot_stack[];

#define BOOT_STACK_DOWN (&boot_stack)
#define BOOT_STACK_TOP (&boot_stack_top)
