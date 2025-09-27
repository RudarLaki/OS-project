#ifndef PROJECT_BASE_MEMALLOCATOR_HPP
#define PROJECT_BASE_MEMALLOCATOR_HPP

#include "../lib/hw.h"
#include "list.hpp"

class MemAllocator {

    public:
    //static List<size_t> slobodni;
    
   
    static void* mem_alloc(size_t size);

    static int mem_free (void* ptr);

};


#endif