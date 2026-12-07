#include <stdint.h>
#include "syscall.h"
#include "io.h"

__attribute__((naked))
extern void SVC_Handler(void) {
    __asm__ volatile( // check which stack contains the saved CPU context
            "TST LR, #4 \n" // set CPU condition flag to 1 if PSP was used, 0 if MSP was used.
            "ITE EQ \n" // execute first instruction if equal, second if not
            "MRSEQ R0, MSP \n" // move MSP to R0
            "MRSNE R0, PSP \n" // move PSP to R0
            "MOV R1, R4 \n" // R4 contains the syscall code. This is passed as a second argument to svc_handler_c.
            "B svc_handler_c \n" // Branch to function
            ); // R0 now contains addr of the stack with the exception frame
               // R0 is also the first parameter of a function! very smart assembly :)
}

void svc_handler_c(uint32_t *frame, uint32_t svc_message) {
    io_init();
    puts("Syscall number: ");
    putint32(syscall_dispatch(svc_message, frame[0]));
    puts("\n");
}

