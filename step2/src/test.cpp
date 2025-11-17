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

#include <omnetpp.h>
#include <logistic.h>
#include <datasets.h>

using namespace omnetpp;

class Test : public cSimpleModule
{
public:

protected:
    void initialize() override;
    void handleMessage(cMessage* msg) override;
};

Define_Module(Test);

void Test::initialize()
{
    const idx_file_t images{"train-images.idx3-ubyte"};
    const idx_file_t labels{"train-labels.idx1-ubyte"};

    auto total_images = images.get_dimensions()[0];
    const auto image_size = images.data_size(1);

    std::array allowed_digits = {0, 7};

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
        allowed_images.push_back(image);
        allowed_labels.push_back(label_array[i] == allowed_digits[0] ? 0 : 1);
    }

    std::vector<std::vector<double>> training_images;
    std::vector<double> training_labels;

    std::vector<std::vector<double>> testing_images;
    std::vector<double> testing_labels;

    total_images = allowed_labels.size();
    auto training_images_count = static_cast<size_t>(static_cast<double>(total_images) * 0.9);

    for (size_t i = 0; i < training_images_count; i++)
    {
        std::vector<double> image;
        image.reserve(image_size);
        for (size_t j = 0; j < image_size; j++)
            image.push_back(allowed_images[i][j] / 255.0);
        training_images.push_back(image);
        training_labels.push_back(allowed_labels[i]);
    }

    for (size_t i = training_images_count; i < total_images; i++)
    {
        std::vector<double> image;
        image.reserve(image_size);
        for (size_t j = 0; j < image_size; j++)
            image.push_back(allowed_images[i][j] / 255.0);
        testing_images.push_back(image);
        testing_labels.push_back(allowed_labels[i]);
    }

    blt::logistic_regression_t logistic{static_cast<int>(image_size), 0.0001, 100};

    logistic.train(training_images, training_labels, 1000);

    blt::size_t correct = 0;
    for (size_t i = 0; i < testing_images.size(); i++)
    {
        auto pred = logistic.predict(testing_images[i]);
        BLT_TRACE("{}: {}", testing_labels[i], pred);
        if (pred == testing_labels[i])
            correct++;
    }
    BLT_INFO("Accuracy: {}", static_cast<double>(correct) / testing_images.size());

}

void Test::handleMessage(cMessage* msg)
{
}