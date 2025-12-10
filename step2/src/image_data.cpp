/*
 *  <Short Description>
 *  Copyright (C) 2025  Brett Terpstra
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

#include <image_data.h>
#include <datasets.h>
#include "defines.hh"

constexpr double TRAIN_RATIO = 0.9;

ClientImageData image_t::serialize() const
{
    ClientImageData image;
    image.setWidth(width);
    image.setHeight(height);
    image.setDataArraySize(width * height);
    for (size_t i = 0; i < width * height; i++)
        image.setData(i, data[i]);
    image.setByteLength(static_cast<long>(width * height * sizeof(double) + sizeof(int) * 3));
    return image;
}

image_resource_manager_t::image_resource_manager_t(const blt::i32 d1, const blt::i32 d2)
{
    const idx_file_t images{images_file};
    const idx_file_t labels{image_labels};

    auto total_images = images.get_dimensions()[0];
    const auto image_size = images.data_size(1);
    const auto width = images.get_dimensions()[1];
    const auto height = images.get_dimensions()[2];

    std::array allowed_digits = {d1, d2};

    auto& image_array = images.get_data_as<blt::u8>();
    auto& label_array = labels.get_data_as<blt::u8>();

    std::vector<std::vector<blt::u8>> allowed_images;
    std::vector<blt::u8> allowed_labels;

    for (size_t i = 0; i < total_images; i++)
    {
        if (std::find(allowed_digits.begin(), allowed_digits.end(), label_array[i]) == allowed_digits.end())
            continue;
        std::vector<blt::u8> image;
        image.resize(image_size);
        std::memcpy(image.data(), &image_array[i * image_size], image_size);
        allowed_images.push_back(std::move(image));
        allowed_labels.push_back(label_array[i] == allowed_digits[0] ? 0 : 1);
    }

    std::vector<std::vector<double>> training_images;
    std::vector<double> training_labels;

    std::vector<std::vector<double>> testing_images;
    std::vector<double> testing_labels;

    total_images = allowed_labels.size();
    auto training_images_count = static_cast<size_t>(static_cast<double>(total_images) * TRAIN_RATIO);

    for (size_t i = 0; i < training_images_count; i++)
    {
        std::vector<double> image;
        image.reserve(image_size);
        for (size_t j = 0; j < image_size; j++)
            image.push_back(allowed_images[i][j] / 255.0);
        training_images.push_back(std::move(image));
        training_labels.push_back(allowed_labels[i]);
    }

    for (size_t i = training_images_count; i < total_images; i++)
    {
        std::vector<double> image;
        image.reserve(image_size);
        for (size_t j = 0; j < image_size; j++)
            image.push_back(allowed_images[i][j] / 255.0);
        testing_images.push_back(std::move(image));
        testing_labels.push_back(allowed_labels[i]);
    }

    for (const auto& [image, label] : blt::zip(training_images, training_labels))
    {
        if (label == 0)
            train_digit1.emplace_back(width, height, std::move(image));
        else
            train_digit2.emplace_back(width, height, std::move(image));
    }

    for (const auto& [image, label] : blt::zip(testing_images, testing_labels))
    {
        if (label == 0)
            test_digit1.emplace_back(width, height, std::move(image));
        else
            test_digit2.emplace_back(width, height, std::move(image));
    }
}

void image_resource_manager_t::init(const blt::u32 number_of_clients)
{
    client_data.emplace(number_of_clients);
    blt::u32 client = 0;
    while (!train_digit1.empty())
    {
        client_data.value()[client++].train.digit1.push_back(std::move(train_digit1.back()));
        train_digit1.pop_back();
        client %= number_of_clients;
    }
    while (!train_digit2.empty())
    {
        client_data.value()[client++].train.digit2.push_back(std::move(train_digit2.back()));
        train_digit2.pop_back();
        client %= number_of_clients;
    }
    while (!test_digit1.empty())
    {
        client_data.value()[client++].test.digit1.push_back(std::move(test_digit1.back()));
        test_digit1.pop_back();
        client %= number_of_clients;
    }
    while (!test_digit2.empty())
    {
        client_data.value()[client++].test.digit2.push_back(std::move(test_digit2.back()));
        test_digit2.pop_back();
        client %= number_of_clients;
    }
    BLT_INFO("Client Image Data Initialized");
    for (blt::u32 i = 0; i < number_of_clients; i++)
    {
        BLT_INFO("Client {} has {} images", i + 1,
                 client_data.value()[i].train.digit1.size() + client_data.value()[i].train.digit2.size());
    }
}
