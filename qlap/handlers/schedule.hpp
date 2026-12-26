// Copyright (c) 2026 Mike Kipnis — QuantLibAddIn/Python
#pragma once

#include <ql/time/schedule.hpp>

#include <ql_conversion_helpers.hpp>

namespace QuantLibAddInPython
{

namespace json = boost::json;

inline json::value handle_schedule(const QuantLib::Schedule& schedule)
{
    json::object json_schedule;

    json_schedule["startDate"] = schedule.startDate().serialNumber();
    json_schedule["endDate"] = schedule.endDate().serialNumber();
    json_schedule["frequency"] = QuantLibAddInPython::to_string( schedule.tenor().frequency() );
    json_schedule["businessDayConvention"] = QuantLibAddInPython::to_string( schedule.businessDayConvention() );
    json_schedule["rule"] = QuantLibAddInPython::to_string( schedule.rule() );
    json_schedule["terminationDateBusinessDayConvention"] = QuantLibAddInPython::to_string( schedule.terminationDateBusinessDayConvention() );

    return json_schedule;
}


}
