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
     * @param initialPop_N0 Initial population (must be > 0)
     * @param growthRate_r Intrinsic annual growth rate per year (must be >= 0)
     * @param carryingCapacity_K Carrying capacity (must be >= N0)
     * @param elapsedYears Elapsed time in years (must be >= 0)
     * @return true if all parameters are valid
     */
    static bool validateParameters(double initialPop_N0, double growthRate_r, double carryingCapacity_K, int elapsedYears) {
        if ((initialPop_N0 <= 0.0 || carryingCapacity_K <= 0.0) || (carryingCapacity_K < initialPop_N0) || (growthRate_r < 0.0) || (elapsedYears < 0)) {
            return false;
        }
        return true;
    }

    /**
     * @brief Predict population size after elapsed time t using the logistic growth model.
     * @param initialPop_N0 Initial population at record year y0
     * @param growthRate_r Intrinsic annual growth rate
     * @param carryingCapacity_K Environmental carrying capacity
     * @param elapsedYears Number of years into the future (t = yt - y0)
     * @return Predicted population size N(t)
     * @throws std::invalid_argument if parameters fail validation
     */
    static double predict(double initialPop_N0, double growthRate_r, double carryingCapacity_K, int elapsedYears) {
        if (!validateParameters(initialPop_N0, growthRate_r, carryingCapacity_K, elapsedYears)) {
            throw std::invalid_argument("Invalid population parameters.");
        }

        // Edge case: Zero growth rate or Zero elapsed years leaves population unchanged
        if (growthRate_r == 0.0 || elapsedYears == 0) {
            return initialPop_N0;
        }

        double exponent = -growthRate_r * static_cast<double>(elapsedYears);
        double denominator = 1.0 + ((carryingCapacity_K - initialPop_N0) * std::exp(exponent)) / initialPop_N0;
        return (carryingCapacity_K / denominator);
    }

    static std::string getModelName() {
        return "Logistic Growth Model";
    }
};


#endif //CODE_POPULATIONMODEL_H
