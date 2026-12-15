#include "CircleFitter.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
void SetErrorMessage(char* message, int messageSize, const char* text)
{
#ifdef _MSC_VER
    _snprintf_s(message, messageSize, _TRUNCATE, "%s", text);
#else
    std::snprintf(message, messageSize, "%s", text);
#endif
}
}

namespace {
bool SolveLinearSystem(double matrix[3][4])
{
    for (int column = 0; column < 3; ++column) {
        int pivot = column;
        for (int row = column + 1; row < 3; ++row) {
            if (std::fabs(matrix[row][column]) > std::fabs(matrix[pivot][column])) {
                pivot = row;
            }
        }
        if (std::fabs(matrix[pivot][column]) < 1e-10) {
            return false;
        }
        if (pivot != column) {
            for (int k = column; k < 4; ++k) {
                const double temp = matrix[column][k];
                matrix[column][k] = matrix[pivot][k];
                matrix[pivot][k] = temp;
            }
        }
        const double divisor = matrix[column][column];
        for (int k = column; k < 4; ++k) {
            matrix[column][k] /= divisor;
        }
        for (int row = 0; row < 3; ++row) {
            if (row == column) continue;
            const double factor = matrix[row][column];
            for (int k = column; k < 4; ++k) {
                matrix[row][k] -= factor * matrix[column][k];
            }
        }
    }
    return true;
}
}

bool CircleFitter::Fit(const std::vector<double>& x,
                       const std::vector<double>& y,
                       CircleFit& result,
                       char* errorMessage,
                       int errorMessageSize)
{
    if (x.size() != y.size()) {
        SetErrorMessage(errorMessage, errorMessageSize, "Invalid point data.");
        return false;
    }
    if (x.size() < 3) {
        SetErrorMessage(errorMessage, errorMessageSize, "Select at least 3 points.");
        return false;
    }

    double meanX = 0.0;
    double meanY = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        meanX += x[i];
        meanY += y[i];
    }
    meanX /= static_cast<double>(x.size());
    meanY /= static_cast<double>(y.size());

    double maxExtent = 0.0;
    std::vector<double> normalizedX(x.size());
    std::vector<double> normalizedY(y.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        normalizedX[i] = x[i] - meanX;
        normalizedY[i] = y[i] - meanY;
        maxExtent = std::max(maxExtent, std::fabs(normalizedX[i]));
        maxExtent = std::max(maxExtent, std::fabs(normalizedY[i]));
    }
    if (maxExtent < 1e-8) {
        SetErrorMessage(errorMessage, errorMessageSize, "Repeated points cannot form a circle.");
        return false;
    }
    for (std::size_t i = 0; i < x.size(); ++i) {
        normalizedX[i] /= maxExtent;
        normalizedY[i] /= maxExtent;
    }

    double sxx = 0.0, sxy = 0.0, syy = 0.0, sx = 0.0, sy = 0.0;
    double sxxyy = 0.0, syxyy = 0.0, sxyy = 0.0;
    for (std::size_t i = 0; i < normalizedX.size(); ++i) {
        const double px = normalizedX[i];
        const double py = normalizedY[i];
        const double radiusSquared = px * px + py * py;
        sxx += px * px;
        sxy += px * py;
        syy += py * py;
        sx += px;
        sy += py;
        sxxyy += px * radiusSquared;
        syxyy += py * radiusSquared;
        sxyy += radiusSquared;
    }

    double matrix[3][4];
    const double n = static_cast<double>(normalizedX.size());
    matrix[0][0] = sxx; matrix[0][1] = sxy; matrix[0][2] = sx; matrix[0][3] = -sxxyy;
    matrix[1][0] = sxy; matrix[1][1] = syy; matrix[1][2] = sy; matrix[1][3] = -syxyy;
    matrix[2][0] = sx;  matrix[2][1] = sy;  matrix[2][2] = n;  matrix[2][3] = -sxyy;

    if (!SolveLinearSystem(matrix)) {
        SetErrorMessage(errorMessage, errorMessageSize, "Points are collinear or too unstable.");
        return false;
    }

    const double normalizedCenterX = -0.5 * matrix[0][3];
    const double normalizedCenterY = -0.5 * matrix[1][3];
    const double normalizedRadiusSquared =
        normalizedCenterX * normalizedCenterX +
        normalizedCenterY * normalizedCenterY -
        matrix[2][3];

    if (!(normalizedRadiusSquared > 0.0) ||
        !std::isfinite(normalizedRadiusSquared)) {
        SetErrorMessage(errorMessage, errorMessageSize, "Fit produced an invalid radius.");
        return false;
    }

    result.centerX = meanX + normalizedCenterX * maxExtent;
    result.centerY = meanY + normalizedCenterY * maxExtent;
    result.radius = std::sqrt(normalizedRadiusSquared) * maxExtent;
    if (!std::isfinite(result.centerX) || !std::isfinite(result.centerY) ||
        !std::isfinite(result.radius)) {
        SetErrorMessage(errorMessage, errorMessageSize, "Fit produced invalid values.");
        return false;
    }
    return true;
}
