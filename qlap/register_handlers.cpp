// Copyright (c) 2026 Mike Kipnis — QuantLibAddIn/Python

#include <register_handlers.hpp>

#include <instrument_handlers.hpp>

#include <handlers/generic_handler.hpp>
#include <handlers/ois_handler.hpp>
#include <handlers/bond_handler.hpp>
#include <handlers/vanilla_option_handler.hpp>
#include <handlers/vanillaswap_handler.hpp>
#include <oh/repository.hpp>

#include <qlo/qladdin.hpp>
#include <qlo/overnightindexedswap.hpp>
#include <qlo/bonds.hpp>
#include <qlo/vanillaoption.hpp>
#include <qlo/vanillaswap.hpp>

#include <mutex>

namespace QuantLibAddInPython
{

void registerDefaultHandlers()
{
    static std::once_flag flag;

    std::call_once(flag, []()
    {
        // Register generic handler first.
        registerInstrumentHandler<QuantLibAddin::Instrument>( handleGenericInstrument );
        registerInstrumentHandler<QuantLibAddin::OvernightIndexedSwap>( handleOIS );
        registerInstrumentHandler<QuantLibAddin::Bond>( handleBond );
        registerInstrumentHandler<QuantLibAddin::VanillaOption>( handleVanillaOption );
        registerInstrumentHandler<QuantLibAddin::VanillaSwap>( handleVanillaSwap );
    });
}

}
