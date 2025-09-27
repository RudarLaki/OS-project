//ovde C API
#include "../h/syscall_c.hpp"


//#include "../test/printing.hpp"

void *mem_alloc( size_t size ) {
    uint64 blocks = size / MEM_BLOCK_SIZE;
    void *address;

    //Zaokruzivanje na velicinu bloka
    if( size % MEM_BLOCK_SIZE != 0) {
        blocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    }

    __asm volatile ( "mv a1, %0" : : "r" ( blocks ) );
    __asm volatile ( "li a0, 0x01" ); // load immidiate

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( adress ) );
    return address;
}

int mem_free( void* pointer ) {
    uint64 ret;

    __asm volatile ( "mv a1, %0" : : "r"( pointer ) );
    __asm volatile ( "li a0, 0x02" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}
//TCB**
int thread_create( thread_t* handle, void ( *start_routine ) ( void* ), void* arg ) {
    uint64 ret;
    void* stack = ( start_routine != nullptr ? mem_alloc( DEFAULT_STACK_SIZE ) : nullptr );

    __asm volatile ( "mv a7, %0" : : "r"( arg ) );
    __asm volatile ( "mv a4, %0" : : "r"( stack ) );
    __asm volatile ( "mv a2, %0" : : "r"( start_routine ) );
    __asm volatile ( "mv a1, %0" : : "r"( handle ) );
    __asm volatile ( "li a0, 0x11" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int thread_no_start ( thread_t* handle, void ( *start_routine ) ( void* ), void* arg ) {
    uint64 ret;
    void* stack = ( start_routine != nullptr ? mem_alloc( DEFAULT_STACK_SIZE ) : nullptr );

    __asm volatile ( "mv a7, %0" : : "r"( arg ) );
    __asm volatile ( "mv a4, %0" : : "r"( stack ) );
    __asm volatile ( "mv a2, %0" : : "r"( start_routine ) );
    __asm volatile ( "mv a1, %0" : : "r"( handle ) );
    __asm volatile ( "li a0, 0x15" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int thread_exit( ) {
    uint64 ret;

    __asm volatile ( "li a0, 0x12" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

void thread_dispatch() {
    __asm volatile ( "li a0, 0x13" );

    __asm volatile ( "ecall" );
}

void thread_start( TCB* thread ) {
    __asm volatile ( "mv a1, %0" : : "r"(thread) );
    __asm volatile ( "li a0, 0x14" );

    __asm volatile ( "ecall" );
}

int sem_open( sem_t* handle, unsigned init ) {
    uint64 ret;

    __asm volatile ( "mv a2, %0" : : "r"( init ) );
    __asm volatile ( "mv a1, %0" : : "r"( handle ) );
    __asm volatile ( "li a0, 0x21" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int sem_close( sem_t handle ) {
    uint64 ret;

    __asm volatile ( "mv a1, %0" : : "r"( handle ) );
    __asm volatile ( "li a0, 0x22" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int sem_wait( sem_t id ) {
    uint64 ret;

    __asm volatile ( "mv a1, %0" : : "r"( id ) );
    __asm volatile ( "li a0, 0x23" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int sem_signal( sem_t id ) {
    uint64 ret;

    __asm volatile ( "mv a1, %0" : : "r"( id ) );
    __asm volatile ( "li a0, 0x24" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

int sem_trywait ( sem_t id ) {
    uint64 ret;

    __asm volatile ( "mv a1, %0" : : "r"( id ) );
    __asm volatile ( "li a0, 0x26" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( ret ) );

    return ret;
}

char getc() {
    char c;
    __asm volatile ( "li a0, 0x41" );

    __asm volatile ( "ecall" );

    __asm volatile ( "mv %0, a0" : "=r"( c ) );

    return c;
}

void putc( char c ) {
    __asm volatile ( "mv a1, %0" : : "r"( c ) );
    __asm volatile ( "li a0, 0x42" );

    __asm volatile ( "ecall" );
}

int time_sleep( time_t time ) {
    return 0;
}