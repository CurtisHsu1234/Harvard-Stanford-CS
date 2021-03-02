#include "io61.hh"
#include <sys/types.h>
#include <sys/stat.h>
#include <climits>
#include <cerrno>

// io61.c
//    YOUR CODE HERE!


// io61_file
//    Data structure for io61 file wrappers. Add your own stuff.

struct io61_file {
    int fd;
    unsigned char buf[4096];
    off_t pos = 0;
    size_t sz = 0;

    unsigned char write_buf[4096]; 
    size_t total = 0; 

    size_t file_ptr;
    size_t unchanged_file_ptr;
    size_t used = 0;
    int rev = 0;
};


// io61_fdopen(fd, mode)
//    Return a new io61_file for file descriptor `fd`. `mode` is
//    either O_RDONLY for a read-only file or O_WRONLY for a
//    write-only file. You need not support read/write files.

io61_file* io61_fdopen(int fd, int mode) {
    assert(fd >= 0);
    io61_file* f = new io61_file;
    f->fd = fd;
    (void) mode;
    return f;
}


// io61_close(f)
//    Close the io61_file `f` and release all its resources.

int io61_close(io61_file* f) {
    io61_flush(f);
    int r = close(f->fd);
    delete f;
    return r;
}


// io61_readc(f)
//    Read a single (unsigned) character from `f` and return it. Returns EOF
//    (which is -1) on error or end-of-file.

int io61_readc(io61_file* f) {   

    if (f -> used == 0) {
        if (f -> file_ptr != 0) {
            f -> rev = 1;
        }

        f -> used = 1;
    }

    if (f -> rev == 1) {

        if (f -> sz != 0) {
            if (f -> pos >= 0) {            
                f -> pos -= 1;
                return f -> buf[f -> pos + 1];            
            } 
        }
        
        int a = 0;
        if (f -> file_ptr - 4095 >= 0) {
            lseek(f->fd, (off_t) f -> file_ptr - 4095, SEEK_SET);
            a = read(f->fd, f -> buf, 4096);
        } else {
            lseek(f->fd, 0, SEEK_SET);
            a = read(f->fd, f -> buf, f -> file_ptr + 1);
        }

        if (a != -1 && a != 0) {  
            f -> sz = a;    
            f -> pos = 4095;
            f -> pos -= 1;
        
            return f -> buf[f -> pos + 1];
        } else {
            return -1;
        }

    } else {

        if (f -> sz != 0) {
            if (f -> pos < f -> sz) {            
                f -> pos += 1;
                return f -> buf[f -> pos - 1];            
            } 
        }
        
        int a = read(f->fd, f -> buf, 4096);

        if (a != -1 && a != 0) {  
            f -> sz = a;    
            f -> pos = 0;
            f -> pos += 1;
        
            return f -> buf[f -> pos - 1];
        } else {
            return -1;
        }

    }

}


// io61_read(f, buf, sz)
//    Read up to `sz` characters from `f` into `buf`. Returns the number of
//    characters read on success; normally this is `sz`. Returns a short
//    count, which might be zero, if the file ended before `sz` characters
//    could be read. Returns -1 if an error occurred before any characters
//    were read.

ssize_t io61_read(io61_file* f, char* buf, size_t sz) {
    //size_t number = 0;
    
    if (sz == 4096) {
                            
            int a = read(f->fd, f -> buf, 4096);
            
            if (a == -1) {            
                return -1;
            }

            for (int i = 0; i < a; ++i) {
                buf[i] = (int) f -> buf[i];        
                //++number;
            }

            return a;
                                
    } else if (sz < 4096) {
                                    
            int a = read(f->fd, f -> buf, sz);
            
            if (a == -1) {            
                return -1;
            }

            for (int i = 0; i < a; ++i) {
                buf[i] = (int) f -> buf[i];        
                //++number;
            }

            return a;                                
    }

    //return number;

    // Note: This function never returns -1 because `io61_readc`
    // does not distinguish between error and end-of-file.
    // Your final version should return -1 if a system call indicates
    // an error.
}


// io61_writec(f)
//    Write a single character `ch` to `f`. Returns 0 on success or
//    -1 on error.

int io61_writec(io61_file* f, int ch) {    

    if (f -> total == 4096) {
        f -> total = 0;
    }

    f -> write_buf[f -> total] = ch;
    f -> total += 1;
    if (f -> total != 4096) {
        return 0;
    }
    
    if (write(f->fd, f -> write_buf, 4096) == 4096) {
        return 0;
    } else {
        return -1;
    }
}



// io61_write(f, buf, sz)
//    Write `sz` characters from `buf` to `f`. Returns the number of
//    characters written on success; normally this is `sz`. Returns -1 if
//    an error occurred before any characters were written.

ssize_t io61_write(io61_file* f, const char* buf, size_t sz) {
    size_t nwritten = 0;

    if (sz == 4096) {        
            
            int i = write(f->fd, buf, 4096);

            if (i == -1) {
                return -1;
            }
            
            nwritten += i;       

    } else if (sz < 4096) {       
            
            int i = write(f->fd, buf, sz);

            if (i == -1) {
                return -1;
            }
            
            nwritten += i;       

    }
    
    if (nwritten != 0 || sz == 0) {
        return nwritten;
    } else {
        return -1;
    }
}


// io61_flush(f)
//    Forces a write of all buffered data written to `f`.
//    If `f` was opened read-only, io61_flush(f) may either drop all
//    data buffered for reading, or do nothing.

int io61_flush(io61_file* f) {
    (void) f;
    return 0;
}


// io61_seek(f, pos)
//    Change the file pointer for file `f` to `pos` bytes into the file.
//    Returns 0 on success and -1 on failure.

int io61_seek(io61_file* f, off_t pos) {
    off_t r = lseek(f->fd, (off_t) pos, SEEK_SET);
    if (r == (off_t) pos) {
        f -> file_ptr = pos;
        return 0;
    } else {
        return -1;
    }
}

// You shouldn't need to change these functions.

// io61_open_check(filename, mode)
//    Open the file corresponding to `filename` and return its io61_file.
//    If `!filename`, returns either the standard input or the
//    standard output, depending on `mode`. Exits with an error message if
//    `filename != nullptr` and the named file cannot be opened.

io61_file* io61_open_check(const char* filename, int mode) {
    int fd;
    if (filename) {
        fd = open(filename, mode, 0666);
    } else if ((mode & O_ACCMODE) == O_RDONLY) {
        fd = STDIN_FILENO;
    } else {
        fd = STDOUT_FILENO;
    }
    if (fd < 0) {
        fprintf(stderr, "%s: %s\n", filename, strerror(errno));
        exit(1);
    }
    return io61_fdopen(fd, mode & O_ACCMODE);
}


// io61_filesize(f)
//    Return the size of `f` in bytes. Returns -1 if `f` does not have a
//    well-defined size (for instance, if it is a pipe).

off_t io61_filesize(io61_file* f) {
    struct stat s;
    int r = fstat(f->fd, &s);
    if (r >= 0 && S_ISREG(s.st_mode)) {
        return s.st_size;
    } else {
        return -1;
    }
}
