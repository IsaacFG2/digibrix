#define linearToGamma(c) mix(1.055 * pow((c), vec3(1.0 / 2.4)) - 0.055, (c) * 12.92, lessThanEqual((c), vec3(0.0031308)))
#define gammaToLinear(c) mix(pow(((c) + 0.055) / 1.055, vec3(2.4)), (c) / 12.92, lessThanEqual((c), vec3(0.04045)))
