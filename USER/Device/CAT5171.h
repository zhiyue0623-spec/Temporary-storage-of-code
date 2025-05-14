#ifndef  __CAT5171_h__
#define  __CAT5171_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_CAT5171 define start -------------------------------------------------*/
#ifndef ENABLE_USE_CAT5171
#define ENABLE_USE_CAT5171      0
#endif
#if(ENABLE_USE_CAT5171)
/* --------------------------------------------------------------------------------*/

#define  CAT5171_ADDR   0x58
#define  CTYPE_POT      0
#define  ATYPE_POT      BIT1

#define  POT_MAX        255
#define  POT_DEFAULT    128

#define  RS             BIT6
#define  SHOT_DOWN      BIT5

void DigitalPotOutput(u16 PotCHN, u16 PotData);
u8 ReadDigitalPotWiper(u16 PotCHN);
void DigitalPotLowPower(u16 PotCHN);


 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_AD5420 */

#ifdef __cplusplus
}
#endif

#endif /* __CAT5171_h__ */

