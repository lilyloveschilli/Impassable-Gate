/*
** Cross-platform write function header
** Works on both Windows and Unix systems
*/

#ifndef CROSS_PLATFORM_WRITE_H
#define CROSS_PLATFORM_WRITE_H

/**
 * Cross-platform write function that works on both Windows and Unix
 * @param fd File descriptor (0=stdin, 1=stdout, 2=stderr)
 * @param buf Buffer to write
 * @param count Number of bytes to write
 * @return Number of bytes written, or -1 on error
 */
int cross_platform_write(int fd, const void *buf, int count);

#endif /* CROSS_PLATFORM_WRITE_H */