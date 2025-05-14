#ifndef __mcuSystemDelay_h__
#define __mcuSystemDelay_h__

#define SYSFreqMHz							4


void udelay_ms(uint16_t nms);
void udelay_us(uint32_t nus);
void udelay_init(uint32_t sysfreq);




#endif
