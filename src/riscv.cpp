#include "../h/riscv.hpp"
#include "../lib/console.h"
#include "../lib/mem.h"
#include "../h/memAllocator.hpp"
#include "../h/syscall_c.hpp"
#include "../h/tcb.hpp"
#include "../h/opcodes.hpp"
#include "../h/semaphore.hpp"

void Riscv::popSppSpie() {
    mc_sstatus(SSTATUS_SPP);
    __asm volatile("csrw sepc, ra");
    __asm volatile("sret");
}

void Riscv::handleSupervisorTrap() {
    uint64 scause = r_scause();
    if (scause == 0x0000000000000008ULL || scause == 0x0000000000000009ULL) //ecall iz user ili supervisor mode-a
    {

        volatile uint64 sepc = r_sepc() + 4;
        volatile uint64 sstatus = r_sstatus();

        uint64 razlogZaSistemski;

        __asm volatile ("ld %0, 10 * 8(fp)" : "=r" (razlogZaSistemski));

        switch (razlogZaSistemski) {

            case  MEM_ALLOC : {
                uint64 size;
                uint64 ptr;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r"(size));
                size = size * MEM_BLOCK_SIZE;
                ptr = (uint64)MemAllocator::mem_alloc((size_t)size);
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r"(ptr));
                break;
            }

            case  MEM_FREE : {
                uint64  ptr;
                uint64 ret;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (ptr));
                ret = MemAllocator::mem_free((void*)ptr);
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case THREAD_CREATE : {
                uint64 handle, start_routine, arg, stack_space;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                __asm volatile ("ld %0, 12 * 8(fp)" : "=r" (start_routine));
                __asm volatile ("ld %0, 13 * 8(fp)" : "=r" (arg));
                __asm volatile ("ld %0, 14 * 8(fp)" : "=r" (stack_space));
                TCB* newThread = TCB::createThread((TCB::Body)start_routine, (void*)arg, (char*)stack_space);
                *((TCB**)handle) = newThread;
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case THREAD_EXIT : {
                uint64 ret = 0;
                TCB::running->setFinished(true);
                TCB::dispatch();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            // case DISPATCH : {
            //     TCB::dispatch();
            //     break;
            // }

            case GETC : {
                char c = __getc();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (c));
                break;
            }
            case PUTC : {
                char c;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (c));
                __putc(c);
                break;
            }

            case SEM_OPEN : {
                uint64 handle, init;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                __asm volatile ("ld %0, 12 * 8(fp)" : "=r" (init));
                Semaphore* newSem = Semaphore::createSemaphore(init);
                *((Semaphore**)handle) = newSem;
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case SEM_CLOSE : {
                uint64 handle;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                ((Semaphore*)handle)->close();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case SEM_WAIT : {
                uint64 handle;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                ((Semaphore*)handle)->wait();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case SEM_SIGNAL : {
                uint64 handle;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                ((Semaphore*)handle)->signal();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }

            case SEM_TRYWAIT : {
                uint64 handle;
                uint64 ret = 0;
                __asm volatile ("ld %0, 11 * 8(fp)" : "=r" (handle));
                ((Semaphore*)handle)->trywait();
                __asm volatile ("sd %0, 10 * 8(fp)" : : "r" (ret));
                break;
            }
        }

        w_sstatus(sstatus);
        w_sepc(sepc);
    }
    else if (scause == 0x8000000000000001ULL)
    {
        mc_sip(SIP_SSIP);
    }
    else if (scause == 0x8000000000000009ULL)
    {
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    }
    else
    {
        char chScause = scause + '0';
        __putc('F');__putc('A');__putc('T');__putc('A');__putc('L');__putc(' ');
        __putc('E');__putc('R');__putc('R');__putc('O');__putc('R');__putc('\n');
        __putc('S');__putc('C');__putc('A');__putc('U');__putc('S');__putc('E');__putc(' ');__putc(chScause);__putc('\n');

        *(int*)0x100000 = 0x5555;
    }
}