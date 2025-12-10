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

#ifndef STEP2_IMAGE_DATA_H
#define STEP2_IMAGE_DATA_H

#include <optional>
#include <stdexcept>
#include <vector>
#include <blt/std/types.h>
#include <image_data_m.h>

struct image_t
{
    blt::u32 width, height;
    std::vector<double> data;

    image_t(const blt::u32 width, const blt::u32 height, std::vector<double> data)
        : width(width),
          height(height),
          data(std::move(data))
    {
    }

    [[nodiscard]] ClientImageData serialize() const;
};

struct training_data_t
{
    std::vector<image_t> digit1, digit2;
};

struct testing_data_t
{
    std::vector<image_t> digit1, digit2;
};

struct client_data_t
{
    training_data_t train;
    testing_data_t test;
};

class image_resource_manager_t
{
public:
    image_resource_manager_t(blt::i32 digit1, blt::i32 digit2);

    void init(blt::u32 number_of_clients);

    client_data_t& get_client_data(const blt::u32 client_id)
    {
        if (!client_data)
            throw std::runtime_error("Client data not initialized");
        return client_data.value()[client_id];
    }

private:
    std::vector<image_t> train_digit1, train_digit2, test_digit1, test_digit2;
    std::optional<std::vector<client_data_t>> client_data;
};

inline constexpr blt::i32 digit1 = 3;
inline constexpr blt::i32 digit2 = 7;
inline image_resource_manager_t image_resource_manager{digit1, digit2};

#endif //STEP2_IMAGE_DATA_H
