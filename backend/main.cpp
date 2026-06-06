#define ASIO_STANDALONE
#include "crow/crow.h"

#include "lexer/Lexer.h"
#include "parser/Parser.h"
#include "parser/TreeUtils.h"

#include "predictive/FirstFollow.h"
#include "predictive/ParseTable.h"
#include "predictive/PredictiveParser.h"
#include "predictive/PredictiveTreeUtils.h"

#include "lr/SLRParser.h"
#include "lr/SLRTable.h"
#include <fstream>
#include <sstream>

int main()
{
    crow::SimpleApp app;

    // ======================
    // INDEX.HTML
    // ======================

    CROW_ROUTE(app, "/")([]()
    {
        std::ifstream file("../frontend/index.html");

        if (!file.is_open())
        {
            return crow::response(
                500,
                "Failed to load index.html"
            );
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        crow::response res(buffer.str());

        res.set_header(
            "Content-Type",
            "text/html"
        );

        return res;
    });

    // ======================
    // APP.JS
    // ======================

    CROW_ROUTE(app, "/app.js")([]()
    {
        std::ifstream file("../frontend/app.js");

        if (!file.is_open())
        {
            return crow::response(
                500,
                "Failed to load app.js"
            );
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        crow::response res(buffer.str());

        res.set_header(
            "Content-Type",
            "application/javascript"
        );

        return res;
    });

    // ======================
    // STYLE.CSS
    // ======================

    CROW_ROUTE(app, "/style.css")([]()
    {
        std::ifstream file("../frontend/style.css");

        if (!file.is_open())
        {
            return crow::response(
                500,
                "Failed to load style.css"
            );
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        crow::response res(buffer.str());

        res.set_header(
            "Content-Type",
            "text/css"
        );

        return res;
    });

    // ======================
    // COMPILE API
    // ======================

    CROW_ROUTE(app, "/compile")
    .methods("POST"_method)
    ([](const crow::request& req)
    {
        auto body =
            crow::json::load(req.body);

        if (!body)
        {
            return crow::response(
                400,
                "Invalid JSON"
            );
        }

        std::string code =
            body["code"].s();

        std::string parserMode = "rd";

        if (body.has("parserMode"))
        {
            parserMode =
                body["parserMode"].s();
        }

        // ======================
        // LEXER
        // ======================

        Lexer lexer(code);

        auto tokens =
            lexer.tokenize();

        crow::json::wvalue result;

        crow::json::wvalue tokenList(
            crow::json::type::List
        );

        for (
            size_t i = 0;
            i < tokens.size();
            i++
        )
        {
            crow::json::wvalue t;

            t["type"] =
                tokenTypeToString(
                    tokens[i].type
                );

            t["lexeme"] =
                tokens[i].lexeme;

            t["line"] =
                tokens[i].line;

            t["column"] =
                tokens[i].column;

            tokenList[i] =
                std::move(t);
        }

        result["tokens"] =
            std::move(tokenList);

        // ==================================================
        // LL(1) PREDICTIVE PARSER
        // ==================================================

        if (parserMode == "ll1")
{
    PredictiveParser pp(tokens);

    bool accepted =
        pp.parse();

    result["status"] =
        accepted
            ? "LL(1) Accepted"
            : "LL(1) Rejected";

    result["accepted"] =
        accepted;

    // ==========================
    // PARSE TREE
    // ==========================

    ParseTreeNode* root =
        pp.getRoot();

    if (root)
    {
        result["tree"] =
            predictiveTreeToJson(root);
    }
    else
    {
        result["tree"] =
            "Parse Tree Not Generated";
    }

    // ==========================
    // TRACE
    // ==========================

    crow::json::wvalue traceList(
        crow::json::type::List
    );

    const auto& trace =
        pp.getTrace();

    for (
        size_t i = 0;
        i < trace.size();
        i++
    )
    {
        crow::json::wvalue row;

        row["stack"] =
            trace[i].stack;

        row["input"] =
            trace[i].input;

        row["action"] =
            trace[i].action;

        traceList[i] =
            std::move(row);
    }

    result["predictiveTrace"] =
        std::move(traceList);

    result["errors"] =
        crow::json::wvalue::list();

    result["symbolTable"] =
        crow::json::wvalue::list();
}
else if (parserMode == "slr")
{
    SLRTable table;

    table.build();

    std::cout
        << "\n================================"
        << "\nSLR TABLE GENERATED"
        << "\n================================"
        << std::endl;

    std::cout
        << "Total States = "
        << table.states.size()
        << std::endl;

    table.printStates();

    table.printTable();

    SLRParser parser(tokens);

    bool accepted =
        parser.parse();
    crow::json::wvalue traceList(
    crow::json::type::List
);

const auto& trace =
    parser.getTrace();

for (
    size_t i = 0;
    i < trace.size();
    i++
)
{
    crow::json::wvalue row;

    row["state"] =
        trace[i].stack;

    row["lookahead"] =
        trace[i].input;

    row["action"] =
        trace[i].action;

    traceList[i] =
        std::move(row);
}

result["slrTrace"] =
    std::move(traceList);

crow::json::wvalue actionList(
    crow::json::type::List
);

int idx = 0;

for (const auto& entry : table.action)
{
    crow::json::wvalue row;

    row["state"] =
        entry.first.first;

    row["symbol"] =
        entry.first.second;

    row["value"] =
        entry.second;

    actionList[idx++] =
        std::move(row);
}

result["slrTable"]["action"] =
    std::move(actionList);

result["accepted"] =
    accepted;

result["status"] =
    accepted
        ? "SLR Accepted"
        : "SLR Rejected";

result["tree"] =
    "SLR Parse Tree Coming Soon";

crow::json::wvalue errorsList(
    crow::json::type::List
);

const auto& errors =
    parser.getErrors();

for(size_t i = 0; i < errors.size(); i++)
{
    errorsList[i] = errors[i];
}

result["errors"] =
    std::move(errorsList);

result["symbolTable"] =
    crow::json::wvalue::list();
}
        // ==================================================
        // RECURSIVE DESCENT PARSER
        // ==================================================

        else
        {
            Parser parser(tokens);

            Node* root =
                parser.parse();

            bool success =
                (root != nullptr);

            if (root)
            {
                result["tree"] =
                    nodeToJson(root);
            }
            else
            {
                result["tree"] =
                    "Parsing Failed";
            }

            auto errors =
                parser.getErrors();

            crow::json::wvalue errorsList(
                crow::json::type::List
            );

            for (
                size_t i = 0;
                i < errors.size();
                i++
            )
            {
                errorsList[i] =
                    errors[i];
            }

            result["errors"] =
                std::move(errorsList);

            result["status"] =
                success
                    ? "Parsed Successfully"
                    : "Syntax Errors Found";

            result["symbolTable"] =
                crow::json::wvalue::list();
        }

        return crow::response(result);
    });
    std::string source =
    R"(

    program test
    {
        void main()
        {
            print(5 + 3);
        }
    }

    )";

    Lexer lexer(source);

    auto tokens =
        lexer.tokenize();

    SLRTable table;

    table.build();

    table.printStates();

    table.printTable();

    SLRParser parser(tokens);

    bool result =
        parser.parse();

    std::cout
        << "\nRESULT = "
        << (result ? "ACCEPTED" : "REJECTED")
        << std::endl;
    // ======================
    // START SERVER
    // ======================

    app.port(18080)
       .multithreaded()
       .run();

    return 0;
}