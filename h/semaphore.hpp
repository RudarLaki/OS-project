//
#ifndef PROJECT_BASE_Semaphore_HPP
#define PROJECT_BASE_Semaphore_HPP
#include "list.hpp"

class TCB;

class Semaphore
{
public:

    ~Semaphore();
    int wait ();
    int signal ();
    int close ();
    int getValue () const { return value; };
    static Semaphore *createSemaphore( int init);

    int trywait();

    Semaphore (int initialValue=0) : closed(false), value(initialValue) {}

protected:
    void block ();
    void deblock ();
    bool closed=false;
    int value;
    int NumOfBlockedThreads = 0;
private:
    List<TCB> blocked;
};

#endif //PROJECT_BASE_Semaphore_HPP