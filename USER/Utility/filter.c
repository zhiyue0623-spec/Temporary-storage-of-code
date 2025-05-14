#include "../main/SystemInclude.h"
//==============================================================================

//unsigned int L; 
unsigned int SAMPLES[ANX][FILTER_ANX];
//unsigned int tempV, *filterPointer, tempMax=0, tempMin=0xffff;

//******************************************************************************
unsigned int ReadDataFromMovingAverage(unsigned char channel)
{
   unsigned int L;
   unsigned long int voltageSum;
     
   // calculate voltageSum
   voltageSum = 0;
   //for (L = 1; L <= FILTER_SIZE; L++) voltageSum += (unsigned long int)SAMPLES[channel][L];
   //voltageSum /= (unsigned long int)FILTER_SIZE;
   
   for (L = 0; L < FILTER_ANX; L++) voltageSum += (unsigned long int)SAMPLES[channel][L];
   voltageSum /= (unsigned long int)FILTER_ANX;
   
   return  (unsigned int)voltageSum;
}

//******************************************************************************
unsigned int MovingAverage(unsigned int voltageBuffer, unsigned int updateScale, unsigned char channel)
{
   unsigned int L, tempV, *filterPointer, tempMax=0, tempMin=0xffff;
   unsigned int voltageFilter;
   unsigned long int voltageSum;
      
   voltageFilter = SAMPLES[channel][FILTER_END];
   voltageSum   = (unsigned long int)voltageFilter;                             //
   voltageSum  *= (unsigned long int)updateScale;                               //
   updateScale  = (unsigned int)(voltageSum >> 9);                              //
   if(voltageBuffer > voltageFilter) tempV  = voltageBuffer - voltageFilter;    //
   else                              tempV  = voltageFilter - voltageBuffer;    //
   
   if(tempV > updateScale)  
   {
      filterPointer = &SAMPLES[channel][0];
      for (L = 0; L <= FILTER_END; L++) *filterPointer++ = voltageBuffer;
      return  voltageBuffer ;
   }
   
   filterPointer = &SAMPLES[channel][1];
   voltageSum    = 0;
   for (L = 1; L <= FILTER_END; L++) 
   { 
       voltageFilter  = *filterPointer;
       filterPointer--;
      *filterPointer  =  voltageFilter;
       filterPointer +=  2;
       voltageSum    +=  (unsigned long int)voltageFilter;
       
       if(voltageFilter > tempMax) tempMax = voltageFilter;
       if(voltageFilter < tempMin) tempMin = voltageFilter;
   }

   SAMPLES[channel][FILTER_END] = voltageBuffer;
   voltageSum                  += (unsigned long int)voltageBuffer;
  
   if(voltageBuffer > tempMax) tempMax = voltageBuffer;
   if(voltageBuffer < tempMin) tempMin = voltageBuffer;
   voltageSum   -=  (unsigned long int)tempMax;
   voltageSum   -=  (unsigned long int)tempMin;
   voltageSum  >>=  FILTER_SHIFT;
   
   return (unsigned int)voltageSum ; 
}




