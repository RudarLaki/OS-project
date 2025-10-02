#include "../h/MemAllocator.hpp"
#include "../h/print.hpp"
#include "../h/syscall_c.h"

/// Total free memory at startup (heap size)
const size_t freeMemSize = (size_t)(HEAP_END_ADDR) - (size_t)HEAP_START_ADDR;

/// Static variables (cannot be initialized in header)
MemAllocator::FreeMem* MemAllocator::freemem_head = (MemAllocator::FreeMem*)HEAP_START_ADDR;
MemAllocator* MemAllocator::myMemAllocator = nullptr;

/// First-fit memory allocation algorithm
void* MemAllocator::mem_alloc(size_t size) {
    if (size <= 0) return nullptr;

    // Number of data blocks required (rounded by caller)
    size_t dataBlocks = size;

    // Total block size = requested + header
    size_t totalSize = dataBlocks * MEM_BLOCK_SIZE + MEM_BLOCK_SIZE;

    bool isHead = false;
    FreeMem* current = freemem_head;

    // Traverse the free list
    for (; current != nullptr; current = current->next) {
        if (current->size >= totalSize) {
            // Case 1: Free block is large enough to split
            if (current->size - totalSize > 2 * MEM_BLOCK_SIZE) {
                if (current == freemem_head) isHead = true;

                FreeMem* allocated = current;
                uint64 oldSize = current->size;
                FreeMem* next = current->next;
                FreeMem* prev = current->prev;

                // Move current pointer to start of new free block
                current = (FreeMem*)((char*)current + totalSize);
                current->size = oldSize - totalSize;
                current->prev = prev;

                if (prev != nullptr) prev->next = current;
                current->next = next;
                if (next != nullptr) next->prev = current;

                if (isHead) freemem_head = current;

                // Update allocated block metadata
                allocated->next = nullptr;
                allocated->prev = nullptr;
                allocated->size = totalSize;

                return (void*)((char*)allocated + MEM_BLOCK_SIZE);

            } else {
                // Case 2: Use the entire free block
                if (current == freemem_head) isHead = true;
                if (isHead) freemem_head = current->next;

                if (current->prev != nullptr) current->prev->next = current->next;
                if (current->next != nullptr) current->next->prev = current->prev;

                current->prev = nullptr;
                current->next = nullptr;

                return (void*)((char*)current + MEM_BLOCK_SIZE);
            }
        }
    }

    // No suitable free block found
    return nullptr;
}

/// Debug: Print free memory list (address + size)
void MemAllocator::printFreeMem() {
    FreeMem* current = freemem_head;
    for (; current != nullptr; current = current->next) {
        printHexa((uint64)current);
        putc('\n');
        printHexa(current->size);
        putc('\n');
    }
}

/// Free a previously allocated block
int MemAllocator::mem_free(void* addr) {
    if (addr == nullptr) return -2;

    // Go back to block header
    size_t headerSize = MEM_BLOCK_SIZE;
    addr = (void*)((char*)addr - headerSize);

    // Find the correct insertion point in the free list
    FreeMem* cur = nullptr;
    if (!freemem_head || (char*)addr < (char*)freemem_head) {
        cur = nullptr;
    } else {
        for (cur = freemem_head;
             cur->next != nullptr && (char*)addr > (char*)(cur->next);
             cur = cur->next);
    }

    FreeMem* newBlock = (FreeMem*)addr;
    newBlock->prev = cur;
    if (cur != nullptr) newBlock->next = cur->next;
    else newBlock->next = freemem_head;

    if (newBlock->next != nullptr) newBlock->next->prev = newBlock;
    if (cur != nullptr) cur->next = newBlock;
    else freemem_head = newBlock;

    // Merge with next block if adjacent
    if (newBlock->next != nullptr &&
        (char*)((char*)newBlock + newBlock->size) == (char*)newBlock->next) {
        newBlock->size += newBlock->next->size;
        newBlock->next = newBlock->next->next;
        if (newBlock->next) newBlock->next->prev = newBlock;
    }

    // Merge with previous block if adjacent
    if (newBlock->prev != nullptr &&
        (char*)((char*)newBlock->prev + newBlock->prev->size) == (char*)newBlock) {
        newBlock->prev->size += newBlock->size;
        newBlock->prev->next = newBlock->next;
        if (newBlock->next) newBlock->next->prev = newBlock->prev;
    }

    return 0;
}

/// Singleton pattern: Initialize allocator instance
MemAllocator* MemAllocator::getInstance() {
    if (myMemAllocator == nullptr) {
        freemem_head = (FreeMem*)HEAP_START_ADDR;
        freemem_head->next = nullptr;
        freemem_head->prev = nullptr;
        freemem_head->size = (size_t)HEAP_END_ADDR - (size_t)HEAP_START_ADDR;

        myMemAllocator = (MemAllocator*)MemAllocator::mem_alloc(
            (sizeof(MemAllocator) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE
        );
    }
    return myMemAllocator;
}
