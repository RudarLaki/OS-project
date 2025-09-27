//
// Created by marko on 20.4.22..
//

#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP

#include "../lib/hw.h"
#include "scheduler.hpp"

// Thread Control Block
class TCB
{
public:
    ~TCB() { delete[] stack; }

    inline bool isFinished() const { return finished; }
    inline void setFinished(bool value) { finished = value; }

    inline bool isActive() const { return active;}
    inline void setActive(bool value) {active = value;}

    inline uint64 getTimeSlice() const { return timeSlice; }

    using Body = void (*)(void*);

    static TCB *createThread (Body body, void* arg, char* stack);

    static void yield();

    static TCB *running;

    static void threadWrapper();

    

    static void dispatch();




    TCB (Body body, void* arg, char* stack): 
        body(body),
        arg(arg),
        stack(stack),
        context({stack != nullptr ? (uint64) stack + DEFAULT_STACK_SIZE: 0, (uint64)&threadWrapper}),
        active(true),
        finished(false){

            if (body != nullptr) Scheduler::put(this);

        }
private:
    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    static void contextSwitch(Context *oldContext, Context *runningContext);

    Body body;
    uint64 timeSlice;
    void* arg;
    char* stack;
    Context context;
    bool active;
    bool finished;

    friend class Riscv;

    

    static uint64 timeSliceCounter;

    static uint64 constexpr STACK_SIZE = 1024;
    static uint64 constexpr TIME_SLICE = 2;
};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
