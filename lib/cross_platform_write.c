/*
** Cross-platform write function
** Works on both Windows and Unix systems
*/

#ifdef _WIN32
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif

/**
 * Cross-platform write function that works on both Windows and Unix
 * @param fd File descriptor (0=stdin, 1=stdout, 2=stderr)
 * @param buf Buffer to write
 * @param count Number of bytes to write
 * @return Number of bytes written, or -1 on error
 */
int cross_platform_write(int fd, const void *buf, int count) {
#ifdef _WIN32
    HANDLE handle;
    DWORD written;
    BOOL success;
    
    // Get the appropriate Windows handle
    switch (fd) {
        case 0: // stdin
            handle = GetStdHandle(STD_INPUT_HANDLE);
            break;
        case 1: // stdout
            handle = GetStdHandle(STD_OUTPUT_HANDLE);
            break;
        case 2: // stderr
            handle = GetStdHandle(STD_ERROR_HANDLE);
            break;
        default:
            // For other file descriptors, try to get handle from CRT
            handle = (HANDLE)_get_osfhandle(fd);
            if (handle == INVALID_HANDLE_VALUE) {
                return -1;
            }
            break;
    }
    
    if (handle == INVALID_HANDLE_VALUE) {
        return -1;
    }
    
    success = WriteFile(handle, buf, count, &written, NULL);
    if (!success) {
        return -1;
    }
    
    return (int)written;
#else
    // Unix/Linux: use standard write system call
    return write(fd, buf, count);
#endif
}