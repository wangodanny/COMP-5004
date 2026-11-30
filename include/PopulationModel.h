//
// Created by Danny on 30/11/2026.
//

#ifndef CODE_POPULATIONMODEL_H
#define CODE_POPULATIONMODEL_H

#include <cmath>
#include <stdexcept>
#include <string>

/**
 * @class PopulationModel
 * @brief Implements the density-limited logistic growth model for population prediction.
 *
 * Formula: N(t) = K / (1 + ((K - N0) * e^(-r*t)) /N0)
 */
class PopulationModel {
public:
    PopulationModel() = default;

    ~PopulationModel() = default;

    /**
     * @brief Validate population model parameters before calculation.
     * @param N0 Initial population (must be > 0)
     * @param r Intrinsic annual growth rate per year (must be >= 0)
     * @param K Carrying capacity (must be >= N0)
     * @param elapsedYears Elapsed time in years (must be >= 0)
     * @return true if all parameters are valid
     */
    static bool validateParameters(double N0, double r, double K, int elapsedYears) {
        if ((N0 <= 0.0 || K <= 0.0) || (K < N0) || (r < 0.0) || (elapsedYears < 0)) {
            return false;
        }
        return true;
    }

    /**
     * @brief Predict population size after elapsed time t using the logistic growth model.
     * @param N0 Initial population at record year y0
     * @param r Intrinsic annual growth rate
     * @param K Environmental carrying capacity
     * @param elapsedYears Number of years into the future (t = yt - y0)
     * @return Predicted population size N(t)
     * @throws std::invalid_argument if parameters fail validation
     */
    static double predict(double N0, double r, double K, int elapsedYears) {
        if (!validateParameters(N0, r, K, elapsedYears)) {
            throw std::invalid_argument("Invalid population parameters.");
        }

        // Edge case: Zero growth rate or Zero elapsed years leaves population unchanged
        if (r == 0.0 || elapsedYears == 0) {
            return N0;
        }

        double exponent = -r * static_cast<double>(elapsedYears);
        double denominator = 1.0 + ((K - N0) * std::exp(exponent)) / N0;
        return (K / denominator);
    }

    /**
     * @brief Calculate intrinsic growth rate r from two population records.
     *
     * Formula: r = ln(N2 / N1) / (y2 - y1)
     */
    static double calculateRateFromObservations(double N1, double N2, int y1, int y2) {
        if (N1 <= 0.0 || N2 <= 0.0 || y2 <= y1) {
            throw std::invalid_argument("Invalid values for growth rate calculation.");
        }
        return (std::log(N2 / N1) / static_cast<double>(y2 - y1));
    }

    static std::string getModelName() {
        return "Logistic Growth Model";
    }
};


#endif //CODE_POPULATIONMODEL_H
