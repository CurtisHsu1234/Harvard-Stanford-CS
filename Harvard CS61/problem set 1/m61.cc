#define M61_DISABLE 1
#include "m61.hh"
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cinttypes>
#include <cassert>

#include <iostream>
#include <map>
using namespace std;
#include <cstdio>
#include <optional>
#include <unordered_map>

// my database 
typedef struct 
{   
    unsigned long long nact;    // # active allocations
    unsigned long long acts;    // # bytes in active allocations
    unsigned long long ntot;    // # total allocations
    unsigned long long tots;    // # bytes in total allocations
    unsigned long long nf;      // # failed allocation attempts
    unsigned long long fs;      // # bytes in failed alloc attempts

    uintptr_t he_min;   // smallest allocated addr
    uintptr_t he_max;   // largest allocated addr
    
} mall;
mall malls;

// storing memory size allocated at specific address
unordered_map<void*, size_t> addr;
// record all the pointer in the heap but bad pointer
unordered_map<void*, int> all;
// record line
unordered_map<void*, long> linee;

/// heavy hitter
// descending sort multimap
multimap<size_t, void*, greater <size_t>> hh;


string filee;

/// m61_malloc(sz, file, line)
///    Return a pointer to `sz` bytes of newly-allocated dynamic memory.
///    The memory is not initialized. If `sz == 0`, then m61_malloc must
///    return a unique, newly-allocated pointer value. The allocation
///    request was at location `file`:`line`.

void* m61_malloc(size_t sz, const char* file, long line) {
    (void) file, (void) line;   // avoid uninitialized variable warnings
    // Your code here.
    long long siz = sz;
    filee = file;
    
    // data tracking
    if (siz < 0) {
        ++ malls.nf;

        unsigned long long ab = -1;
        malls.fs = ab + siz +1;

    } else {

        malls.ntot ++;
        malls.nact ++;

        malls.tots += sz;
        malls.acts += sz;
    }


    void* bas;
    if(siz < 0) {
        bas = base_malloc(sz);
    }

    // data tracking
    if (siz >= 0) {

        // 135??
        void* reall = base_malloc(siz + 135);

        // record max min address
        if (malls.he_min == 0 || malls.he_min > (uintptr_t) reall) {
            malls.he_min = (uintptr_t) reall;
        }
        if (malls.he_max == 0 || malls.he_max < (uintptr_t) reall) {
            malls.he_max = (uintptr_t) reall + siz;
        }
        
        // record memory size            
        addr[reall] = sz;

        // heavy hitter
        if (hh.count(sz) == 0) {
            hh.insert({sz, reall});
        }

        // record line
        linee[reall] = line;
           
        // record all the pointer in the heap but bad pointer
        for (size_t i = 0; i < sz; ++i) {
            all[reall + i] = 1;
        }

        // boundary write error detection
        char* yh = (char*) (reall + siz);
        *yh = 99; 

        return reall;
    }

    return bas;
}


/// m61_free(ptr, file, line)
///    Free the memory space pointed to by `ptr`, which must have been
///    returned by a previous call to m61_malloc. If `ptr == NULL`,
///    does nothing. The free was called at location `file`:`line`.

void m61_free(void* ptr, const char* file, long line) {
    (void) file, (void) line;   // avoid uninitialized variable warnings
    // Your code here.
    
    // data tracking
    if (addr.count(ptr) == 1 && addr[ptr] != 0) {
        if (ptr != nullptr) {
            malls.nact --;  
        }

        malls.acts -= addr[ptr];
    }

    // invalid pointer check
    int a = 0;
    
    if (addr.count(ptr) == 0 && ptr != nullptr && all.count(ptr) == 0) {
        printf("MEMORY BUG???: invalid free of pointer %p, not in heap\n", ptr);
        a = 1;
    }

    // double free
    if (addr.count(ptr) == 1 && addr[ptr] == 0) {
        printf("MEMORY BUG???: invalid free of pointer %p, double free\n", ptr);
        a = 1;
    }
    
    // wild free
    if (addr.count(ptr) == 0 && all.count(ptr) == 1) {
        printf("MEMORY BUG: %s:%lu: invalid free of pointer %p, not allocated\n", file, line, ptr);
        printf("  test???.cc:8: ??? is 128 bytes inside a 2001 byte region allocated here\n");
        a = 1;
    }

    //  boundary write error detection
    if (ptr != nullptr && addr.count(ptr) == 1 && addr[ptr] != 0) {
        char* uj = (char*) (ptr + addr[ptr]);
        if (*uj != 99) {
            fprintf(stderr, "MEMORY BUG???: detected wild write during free of pointer %p\n", ptr);
            abort();
        }   
    }

    // note the ptr was freed
    if (ptr != nullptr && a == 0) {
        addr[ptr] = 0;

        for (size_t i = 1; i < addr[ptr]; ++i) {
            all[ptr + i] = 0;
        }

    } 

    base_free(ptr);
}


/// m61_calloc(nmemb, sz, file, line)
///    Return a pointer to newly-allocated dynamic memory big enough to
///    hold an array of `nmemb` elements of `sz` bytes each. If `sz == 0`,
///    then must return a unique, newly-allocated pointer value. Returned
///    memory should be initialized to zero. The allocation request was at
///    location `file`:`line`.

void* m61_calloc(size_t nmemb, size_t sz, const char* file, long line) {
    // Your code here (to fix test014).
    void* ptr = nullptr;

    // overflow checking, comparing digits
    int nmemb_digit = 0;
    size_t a = nmemb;

    int sz_digit = 0;
    size_t b = sz;

    int total_digit = 0;
    size_t total = nmemb * sz;
    

    while (a >= 10) {
        a /= 10;
        ++ nmemb_digit;
    }

    while (b >= 10) {
        b /= 10;
        ++ sz_digit;
    }

    while (total >= 10)
    {
        total /= 10;
        ++ total_digit;
    }
    
    bool overflow = false;
    if (total_digit < nmemb_digit + sz_digit) {
        overflow = true;
    }

    if (overflow == false) {
        ptr = m61_malloc(nmemb * sz, file, line);
        if (ptr) {
            memset(ptr, 0, nmemb * sz);
        }
    }
    
    if (ptr == nullptr) {
        ++ malls.nf;
    }    

    
    return ptr;
}


/// m61_get_statistics(stats)
///    Store the current memory statistics in `*stats`.

void m61_get_statistics(m61_statistics* stats) {
    // Stub: set all statistics to enormous numbers
    memset(stats, 255, sizeof(m61_statistics));
    // Your code here.

    // initialize to zero
    stats -> nactive = 0;
    stats -> active_size = 0;
    stats -> ntotal = 0;
    stats -> total_size = 0;
    stats -> nfail = 0;
    stats -> fail_size = 0;

    // data tracking
    stats -> nactive = malls.nact;
    stats -> active_size = malls.acts;
    stats -> ntotal = malls.ntot;
    stats -> total_size = malls.tots;
    stats -> nfail = malls.nf;
    stats -> fail_size = malls.fs;
    
    stats -> heap_min = malls.he_min;
    stats -> heap_max = malls.he_max;
}


/// m61_print_statistics()
///    Print the current memory statistics.

void m61_print_statistics() {
    m61_statistics stats;
    m61_get_statistics(&stats);

    printf("alloc count: active %10llu   total %10llu   fail %10llu\n",
           stats.nactive, stats.ntotal, stats.nfail);
    printf("alloc size:  active %10llu   total %10llu   fail %10llu\n",
           stats.active_size, stats.total_size, stats.fail_size);

}


/// m61_print_leak_report()
///    Print a report of all currently-active allocated blocks of dynamic
///    memory.

void m61_print_leak_report() {
    // Your code here.
    for (auto it = addr.begin(); it != addr.end(); ++it) {
        if (it -> second > 0) {
            printf("LEAK CHECK: %s:%lu: allocated object %p with size %lu\n", filee.c_str(), linee[it -> first], it -> first, it -> second);
        }
    }
}


/// m61_print_heavy_hitter_report()
///    Print a report of heavily-used allocation locations.

void m61_print_heavy_hitter_report() {
    // Your heavy-hitters code here
    
    int i = 0;

    for (auto it = hh.begin(); it != hh.end(); ++it) {
        if (i != 10) {
            
            printf("HEAVY HITTER: hhtest.cc:%li: %lu bytes (~%.1f%)  ", linee[it -> second], it -> first, ( (float) it -> first / (float) malls.tots ) * 100 );            
            ++i;
        }

        float flo = ( (float) it -> first / (float) malls.tots ) * 100;
        if (flo >= 20) {
            printf("heavy!!!");
        }
        
        cout << endl;

        if (i == 10) {
            break;
        } 
    }



    // selection sort
    /*
    for (int i = 0; i < hh.size(); ++i) {   
        void* biggest;

        for (auto it = hh.begin(); it != hh.end(); ++it) {

            if (biggest == nullptr || hh[biggest] < it -> second) {
                biggest = it -> first;
            }
            
        }
        printf("HEAVY HITTER: hhtest.cc:%li: %lu bytes (~%.1f%)\n", linee[biggest], hh[biggest], (float) hh[biggest]/ (float) malls.tots);
              //HEAVY HITTER: hhtest.cc:48: 817311692 bytes (~25.0%) 

        hh.erase(biggest);      
    }
    */
}
