// include/clubhub/ConsoleOutput.h
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Team longblackcoffee, ITC Club Hub contributors
#pragma once

#include <string>
#include <string_view>

#include "registration.hpp"

namespace clubhub {

std::string_view statusLabel(RegistrationStatus s);
bool colourEnabled(bool noColorFlag);
std::string formatStatus(RegistrationStatus s, bool colour);
std::string formatError(std::string_view what, std::string_view why,
                        std::string_view next);

}