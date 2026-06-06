#pragma once

#include "PredictiveParser.h"
#include "crow/json.h"

crow::json::wvalue predictiveTreeToJson(
    ParseTreeNode* node
);