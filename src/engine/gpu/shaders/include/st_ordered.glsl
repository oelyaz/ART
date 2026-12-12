/* Order-preserving float <-> uint mapping, so atomicMin/atomicMax on a uint
 * give the float minimum/maximum.  st_minmax.comp writes it, every reader
 * decodes it with st_from_ordered. */
#ifndef ART_ST_ORDERED_GLSL
#define ART_ST_ORDERED_GLSL

uint st_to_ordered(float f)
{
    uint u = floatBitsToUint(f);
    return (u & 0x80000000u) != 0u ? ~u : (u | 0x80000000u);
}

float st_from_ordered(uint o)
{
    uint u = (o & 0x80000000u) != 0u ? (o & 0x7FFFFFFFu) : ~o;
    return uintBitsToFloat(u);
}

#endif
