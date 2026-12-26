// Copyright (c) 2026 Mike Kipnis — QuantLibAddIn/Python

#pragma once

namespace QuantLibAddInPython
{

template <typename T>
inline std::string to_string(const T& value)
{
    std::ostringstream os;
    os << value;
    return os.str();
}

}
