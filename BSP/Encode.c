#include "Encode.h"
int32_t cr;
int32_t last;
int32_t Encoder_error(int32_t encoder)
{
	int32_t max=8192;
	int32_t error = encoder-last;
    if (error > max/2) 
	{
        cr--;
    } else if (error < -max/2) 
	{
        cr++;
    }
	last=encoder;
    return cr*8192+encoder;
}
