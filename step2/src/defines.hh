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

namespace messages
{
    namespace sender
    {
        constexpr int server()
        {
            return 1;
        }

        constexpr int client()
        {
            return 2;
        }
    }

    namespace kind
    {
        constexpr short train()
        {
            return 1;
        }

        constexpr short update_weights()
        {
            return 2;
        }
    }
}

constexpr auto images_file = "train-images.idx3-ubyte";
constexpr auto image_labels = "train-labels.idx1-ubyte";


#endif //STEP1_DEFINES_H
