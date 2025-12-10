#pragma once
/*
 *  Copyright (C) 2024  Brett Terpstra
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef STEP2_LOGISTIC_H
#define STEP2_LOGISTIC_H

#include <blt/math/vectors.h>
#include <blt/math/math.h>
#include <blt/std/random.h>
#include <cmath>
#include <iostream>

struct logistic_data_t
{
    std::vector<double> weights;
    double bias;
};


// adapted from https://medium.com/@sroy10012001/building-logistic-regression-from-scratch-in-c-9b68ab1ff5b8
namespace blt
{
    class logistic_regression_t
    {
    public:
        logistic_regression_t(const int input_dim, const double lr, const int batch_size)
            : weights(input_dim, 0.0), d_weights(input_dim, 0.0), lr(lr), batch_size(batch_size)
        {
        }

        void compute_gradient(const std::vector<double>& x, const double y, const double y_pred)
        {
            const auto l_error = y_pred - y;
            for (size_t i = 0; i < x.size(); i++)
            {
                d_weights[i] += l_error * x[i];
            }
            d_error += l_error;
        }

        void update_parameters()
        {
            for (size_t i = 0; i < weights.size(); i++)
            {
                weights[i] -= lr * d_weights[i];
            }
            b -= lr * d_error;
        }

        static double sigmoid(const double z)
        {
            return 1.0 / (1.0 + std::exp(-z));
        }

        static double binary_cross_entropy(const double y_true, double y_pred)
        {
            y_pred = std::max(std::min(y_pred, 1.0 - EPSILON), static_cast<double>(EPSILON));
            return -(y_true * std::log(y_pred) + (1.0 - y_true) * std::log(1 - y_pred));
        }

        static double dot(const std::vector<double>& a, const std::vector<double>& b)
        {
            double result = 0.0;
            for (size_t i = 0; i < a.size(); i++)
            {
                result += a[i] * b[i];
            }
            return result;
        }

        void train(const std::vector<std::vector<double>>& X, const std::vector<double>& Y, const int epochs)
        {
            std::vector<int> indices(X.size());
            for (size_t i = 0; i < indices.size(); i++) indices[i] = i;
            for (int epoch = 0; epoch < epochs; epoch++)
            {
                std::shuffle(indices.begin(), indices.end(), std::mt19937{std::random_device{}()});
                double total_loss = 0.0;
                for (size_t start = 0; start < X.size(); start += batch_size)
                {
                    const size_t end = std::min(start + batch_size, X.size());
                    zero_grad();
                    for (size_t i = start; i < end; i++)
                    {
                        const int idx = indices[i];
                        const double y_pred = classify(X[idx]);
                        total_loss += binary_cross_entropy(Y[idx], y_pred);
                        compute_gradient(X[idx], Y[idx], y_pred);
                    }
                    // Average gradients
                    const size_t current_batch_size = end - start;
                    for (auto& d : d_weights)
                        d /= static_cast<double>(current_batch_size);
                    d_error /= static_cast<double>(current_batch_size);
                    update_parameters();
                }
                std::cout << "Epoch " << epoch + 1
                    << " | Avg Loss: " << total_loss / X.size()
                    << " | b = " << b << "\n";
            }
        }

        [[nodiscard]] double classify(const std::vector<double>& x) const
        {
            const double z = dot(weights, x) + b;
            return sigmoid(z);
        }

        [[nodiscard]] double predict(const std::vector<double>& x) const
        {
            return classify(x) > 0.5;
        }

        void zero_grad()
        {
            d_error = 0;
            for (auto& w : d_weights)
                w = 0.0;
        }

        [[nodiscard]] logistic_data_t get_weights() const { return {weights, b}; }

    private:
        random::random_t random{std::random_device{}()};
        std::vector<double> weights;
        std::vector<double> d_weights;
        double d_error = 0;
        double b = 0;
        double lr;
        int batch_size;
    };
}

#endif //STEP2_LOGISTIC_H
