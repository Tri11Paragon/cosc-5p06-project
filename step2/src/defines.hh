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

#ifndef STEP1_DEFINES_H
#define STEP1_DEFINES_H

#include <fstream>
#include <unordered_set>
#include <blt/parse/argparse.h>
#include <datasets.h>

enum class SimulationType_t
{
    VERY_NAIVE,
    NAIVE,
};

class BaseStationMessage_t
{
public:
    enum Type : short
    {
        Transmit = 0,
        LocalTrainNetwork = 1,
        ReceiveImageData = 2,
        UpdateWeights = 3,
        FinishedTraining = 4,
    };

    BaseStationMessage_t(const Type type) : m_type(type) // NOLINT
    {
    }

    operator short() const // NOLINT
    {
        return static_cast<short>(m_type);
    }

private:
    Type m_type;
};

class ClientMessage_t
{
public:
    enum Type : short
    {
        Transmit = 0,
        SendData = 1,
        StartTraining = 2,
        UpdateWeights = 3,
        PerformTrainingStep = 4,
        ReceiveData = 5,
    };

    ClientMessage_t(const Type type) : m_type(type) // NOLINT
    {
    }

    operator short() const // NOLINT
    {
        return static_cast<short>(m_type);
    }

private:
    Type m_type;
};

constexpr auto simulation_type = SimulationType_t::NAIVE;
constexpr auto images_file = "train-images.idx3-ubyte";
constexpr auto image_labels = "train-labels.idx1-ubyte";
constexpr size_t weights_size = 28 * 28 * 3;
constexpr long local_steps = 10;

const std::unordered_set<std::string> image_extensions = {".jpg", ".png", ".jpeg"};

#endif //STEP1_DEFINES_H
