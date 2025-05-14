#ifndef __user_stdio
#define __user_stdio

extern unsigned int TXDMode;

void put_one_char(char c, void *dummy);
int printf(const char *format, ...);
#endif
