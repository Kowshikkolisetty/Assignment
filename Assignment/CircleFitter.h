#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>

struct CircleFit
{
    double centerX;
    double centerY;
    double radius;
};

class CircleFitter
{
public:
    static bool Fit(const std::vector<double>& x,
                    const std::vector<double>& y,
                    CircleFit& result,
                    char* errorMessage,
                    int errorMessageSize);
};

#endif
