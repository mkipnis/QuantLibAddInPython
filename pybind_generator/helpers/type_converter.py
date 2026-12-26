# Copyright (c) 2026 Mike Kipnis — QuantLibAddIn/Python

import re

def is_property_type(type_text):
    normalized = re.sub(r"\b(const|volatile)\b|[&*]", "", type_text)
    normalized = re.sub(r"\s+", "", normalized)

    return normalized in (
        "ObjectHandler::property_t",
        "::ObjectHandler::property_t",
    )

type_mapping = {
    "QuantLib::Date": "date",
    "QuantLib::Size": "long",
    "QuantLib::Quote": "double",
    "QuantLib::Real": "double",
    "QuantLib::Natural": "long",
    "QuantLib::Rate": "double",
    "QuantLib::Spread": "double",
}

def convert_type(param_name, type_name, ql_addin_type):

    if is_property_type(type_name):
        quantlib_type = ql_addin_type.get("type", "")

        if not quantlib_type and param_name in {"Trigger", "Permanent"}:
            quantlib_type = "bool"

        quantlib_type = type_mapping.get(quantlib_type, quantlib_type)

        if quantlib_type not in {
            "string", "bool", "int", "long", "double", "date"
        }:
            quantlib_type = "string"

        if quantlib_type == "date":
            call_param = f"qlap::property_from_date({param_name})"
        else:
            cpp_type_mapping = {
                "string": "std::string",
                "bool": "bool",
                "int": "int",
                "long": "long",
                "double": "double",
            }
            cpp_type = cpp_type_mapping[quantlib_type]
            call_param = f"qlap::property_from<{cpp_type}>({param_name})"

        param_details = {
            "lambda_param": f"py::object {param_name}",
            "call_param": call_param,
        }
    else:
        param_details = {
            "lambda_param": f"{type_name} {param_name}",
            "call_param": param_name,
        }

    return param_details


def convert_type_dict(param_name, ql_addin_type):

    quantlib_type = ql_addin_type.get("type", "")

    if not quantlib_type and param_name in {"Trigger", "Permanent", "Overwrite"}:
        quantlib_type = "bool"

    quantlib_type = type_mapping.get(quantlib_type, quantlib_type)

    if quantlib_type not in {
            "string", "bool", "int", "long", "double", "date"
    }:
        quantlib_type = "string"


    py_default_map = {
            "string": "''",
            "bool": "False",
            "int": "0",
            "date": "None",
            "long": "0",
            "double": "0.0",
        }
    if ql_addin_type.get('tensor_rank','') == 'vector':
        py_default = '[]'
    else:
        py_default = py_default_map[quantlib_type]
    call_param = f"data.get('{param_name}', {py_default})"

    param_details = {
            "call_param": call_param,
    }

    if 'description' in ql_addin_type:
        param_details["description"] = f'# {ql_addin_type["description"]}'

    return param_details

