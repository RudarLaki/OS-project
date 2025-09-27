#include "../h/Semaphore.hpp"
#include "../lib/mem.h"
#include "../h/tcb.hpp"
#include "../h/riscv.hpp"
#include "semaphore.hpp"


int Semaphore::wait() {

    value--;
    if (value<0){
        block();
    }
    if (!closed)
        return 0;
    else {                              //Ako je semafor zatvoren NE VRACA -1 UVEK!
        if (NumOfBlockedThreads == 0)   // Ako je broj blokiranih niti 0 to znaci da se nit prvo oslobodila sa signal
            return 0;                   // pa je tek onda zatvoren semafor (sto je regularno).
        else {
            NumOfBlockedThreads--;
            return -1;
        }
    }
}

int Semaphore::signal() {

    if (closed) {
        return -1;
    }
    value++;
    if (value<=0) {
        deblock();
    }
    return 0;
}

int Semaphore::close() {
    if (closed)
        return -1;
    closed = true;
    if (blocked.peekFirst() != nullptr) {
        while (blocked.peekFirst()) {
            blocked.peekFirst()->setActive(true);             //odblokira sve niti koje su bile zablokirane
            Scheduler::put(blocked.peekFirst());
            blocked.removeFirst();
        }
    }

    return 0;
}

void Semaphore::block() {
    NumOfBlockedThreads++;
    TCB::running->setActive(true);                             // blokira jednu nit i stavlja je u red blokiranih
    blocked.addLast(TCB::running);
    TCB::dispatch();
}

void Semaphore::deblock() {
    NumOfBlockedThreads--;
    TCB* temp = blocked.removeFirst();                                //sklanja prvu nit u nizu blokiranih i odblokira je i stavlja u sceduler
    temp->setActive(false);
    Scheduler::put(temp);
}

Semaphore *Semaphore::createSemaphore( int init) {
    return new Semaphore(init);

}

int Semaphore::trywait() {
    value--;
    if (value < 0)
    {
        value++;
        return 1;
    }
    else return 0;
}

Semaphore::~Semaphore(){
    this->close();
}

