// Copyright (c) 2026 Mike Kipnis — QuantLibAddIn/Python

#include <handlers/vanillaswap_handler.hpp>

#include <handlers/cashflows.hpp>
#include <handlers/schedule.hpp>

#include <ql_conversion_helpers.hpp>

namespace QuantLibAddInPython
{

json::value handleVanillaSwap( const InstrumentPtr& instrument, const json::value& input)
{
    boost::shared_ptr<QuantLib::VanillaSwap> vanilla_swap;
    instrument->getLibraryObject(vanilla_swap);

    if (!vanilla_swap)
        throw std::runtime_error("Unable to retrieve VanillaSwap");

    json::object results;

    results["type"] = vanilla_swap->type();
    results["nominal"] = vanilla_swap->nominal();
    results["fixedRate"] = vanilla_swap->fixedRate();
    results["spread"] = vanilla_swap->spread();

    results["fairRate"] = vanilla_swap->fairRate();
    results["fairSpread"] = vanilla_swap->fairSpread();

    results["fixedDayCount"] = QuantLibAddInPython::to_string(vanilla_swap->fixedDayCount());
    results["floatingDayCount"] = QuantLibAddInPython::to_string(vanilla_swap->floatingDayCount());

    results["floatingLegNPV"] = vanilla_swap->floatingLegNPV();
    results["fixedLegNPV"] = vanilla_swap->fixedLegNPV();
    results["floatingLegBPS"] = vanilla_swap->floatingLegBPS();
    results["fixedLegBPS"] = vanilla_swap->fixedLegBPS();
    results["NPV"] = vanilla_swap->NPV();

    results["fixedSchedule"] = handle_schedule(vanilla_swap->fixedSchedule());
    results["floatingSchedule"] = handle_schedule(vanilla_swap->floatingSchedule());

    results["fixedLeg"] = handle_leg(vanilla_swap->fixedLeg());
    results["floatingLeg"] = handle_leg(vanilla_swap->floatingLeg());

    json::object output;

    output["results"] = results;
    output["status"] = "success";
    output["handler"] = "VanillaSwap";
    output["input"] = input;

    return output;
}

}
