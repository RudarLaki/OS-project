.extern _ZN5Riscv20handleSupervisorTrapEv

.align 4
.global _ZN5Riscv14supervisorTrapEv
.type _ZN5Riscv14supervisorTrapEv, @function
_ZN5Riscv14supervisorTrapEv:

    call _ZN5Riscv11pushAllRegsEv

    call _ZN5Riscv20handleSupervisorTrapEv

    call _ZN5Riscv11popAllRegsEv

    sret
