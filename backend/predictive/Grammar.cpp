#include "Grammar.h"

Grammar::Grammar()
{
    loadGrammar();
}

void Grammar::loadGrammar()
{
    // =====================================
    // Program
    // =====================================

    productions["Program"] =
    {
        {
            "program",
            "ident",
            "DeclList",
            "{",
            "MethodList",
            "}"
        }
    };

    // =====================================
    // Global Declarations
    // =====================================

    productions["DeclList"] =
    {
        {"ConstDecl", "DeclList"},
        {"VarDecl", "DeclList"},
        {"ClassDecl", "DeclList"},
        {"EPS"}
    };

    // =====================================
    // ConstDecl
    // =====================================

    productions["ConstDecl"] =
    {
        {
            "final",
            "Type",
            "ident",
            "=",
            "ConstValue",
            ";"
        }
    };

    productions["ConstValue"] =
    {
        {"number"},
        {"charConst"}
    };

    // =====================================
    // VarDecl
    // =====================================

    productions["VarDecl"] =
    {
        {
            "Type",
            "ident",
            "VarDeclTail",
            ";"
        }
    };

    productions["VarDeclTail"] =
    {
        {
            ",",
            "ident",
            "VarDeclTail"
        },
        {"EPS"}
    };

    // =====================================
    // ClassDecl
    // =====================================

    productions["ClassDecl"] =
    {
        {
            "class",
            "ident",
            "{",
            "ClassVarList",
            "}"
        }
    };

    productions["ClassVarList"] =
    {
        {
            "VarDecl",
            "ClassVarList"
        },
        {"EPS"}
    };

    // =====================================
    // Method List
    // =====================================

    productions["MethodList"] =
    {
        {
            "MethodDecl",
            "MethodList"
        },
        {"EPS"}
    };

    // =====================================
    // MethodDecl
    // =====================================

    productions["MethodDecl"] =
    {
        {
            "MethodType",
            "ident",
            "(",
            "FormParsOpt",
            ")",
            "LocalVarList",
            "Block"
        }
    };

    productions["MethodType"] =
    {
        {"Type"},
        {"void"}
    };

    // =====================================
    // Optional Parameters
    // =====================================

    productions["FormParsOpt"] =
    {
        {"FormPars"},
        {"EPS"}
    };

    productions["FormPars"] =
    {
        {
            "Type",
            "ident",
            "FormParsTail"
        }
    };

    productions["FormParsTail"] =
    {
        {
            ",",
            "Type",
            "ident",
            "FormParsTail"
        },
        {"EPS"}
    };

    // =====================================
    // Type
    // =====================================

    productions["Type"] =
    {
        {
            "ident",
            "TypeTail"
        }
    };

    productions["TypeTail"] =
    {
        {
            "[",
            "]"
        },
        {"EPS"}
    };

    // =====================================
    // Local Variables
    // =====================================

    productions["LocalVarList"] =
    {
        {
            "VarDecl",
            "LocalVarList"
        },
        {"EPS"}
    };

    // =====================================
    // Block
    // =====================================

    productions["Block"] =
    {
        {
            "{",
            "StatementList",
            "}"
        }
    };

    productions["StatementList"] =
    {
        {
            "Statement",
            "StatementList"
        },
        {"EPS"}
    };

    // =====================================
    // Statement
    // =====================================

    productions["Statement"] =
    {
        {
            "Designator",
            "StatementTail"
        },

        {
            "if",
            "(",
            "Condition",
            ")",
            "Statement",
            "ElsePart"
        },

        {
            "while",
            "(",
            "Condition",
            ")",
            "Statement"
        },

        {
            "return",
            "ReturnTail",
            ";"
        },

        {
            "read",
            "(",
            "Designator",
            ")",
            ";"
        },

        {
            "print",
            "(",
            "Expr",
            "PrintTail",
            ")",
            ";"
        },

        {
            "Block"
        },

        {
            ";"
        }
    };

    // =====================================
    // Designator Statement
    // =====================================

    productions["StatementTail"] =
    {
        {
            "=",
            "Expr",
            ";"
        },

        {
            "ActPars",
            ";"
        }
    };

    // =====================================
    // Else
    // =====================================

    productions["ElsePart"] =
    {
        {
            "else",
            "Statement"
        },
        {"EPS"}
    };

    // =====================================
    // Return
    // =====================================

    productions["ReturnTail"] =
    {
        {"Expr"},
        {"EPS"}
    };

    // =====================================
    // Print
    // =====================================

    productions["PrintTail"] =
    {
        {
            ",",
            "number"
        },
        {"EPS"}
    };

    // =====================================
    // ActPars
    // =====================================

    productions["ActPars"] =
    {
        {
            "(",
            "ActParsOpt",
            ")"
        }
    };

    productions["ActParsOpt"] =
    {
        {"ExprList"},
        {"EPS"}
    };

    productions["ExprList"] =
    {
        {
            "Expr",
            "ExprListTail"
        }
    };

    productions["ExprListTail"] =
    {
        {
            ",",
            "Expr",
            "ExprListTail"
        },
        {"EPS"}
    };

    // =====================================
    // Condition
    // =====================================

    productions["Condition"] =
    {
        {
            "Expr",
            "Relop",
            "Expr"
        }
    };

    // =====================================
    // Relop
    // =====================================

    productions["Relop"] =
    {
        {"=="},
        {"!="},
        {">"},
        {">="},
        {"<"},
        {"<="}
    };

    // =====================================
    // Expr
    // =====================================

    productions["Expr"] =
    {
        {
            "ExprSign",
            "Term",
            "ExprTail"
        }
    };

    productions["ExprSign"] =
    {
        {"-"},
        {"EPS"}
    };

    productions["ExprTail"] =
    {
        {
            "Addop",
            "Term",
            "ExprTail"
        },
        {"EPS"}
    };

    // =====================================
    // Addop
    // =====================================

    productions["Addop"] =
    {
        {"+"},
        {"-"}
    };

    // =====================================
    // Term
    // =====================================

    productions["Term"] =
    {
        {
            "Factor",
            "TermTail"
        }
    };

    productions["TermTail"] =
    {
        {
            "Mulop",
            "Factor",
            "TermTail"
        },
        {"EPS"}
    };

    // =====================================
    // Mulop
    // =====================================

    productions["Mulop"] =
    {
        {"*"},
        {"/"},
        {"%"}
    };

    // =====================================
    // Factor
    // =====================================

    productions["Factor"] =
    {
        {
            "Designator",
            "FactorTail"
        },

        {
            "number"
        },

        {
            "charConst"
        },

        {
            "new",
            "ident",
            "NewTail"
        },

        {
            "(",
            "Expr",
            ")"
        }
    };

    productions["FactorTail"] =
    {
        {
            "ActPars"
        },
        {"EPS"}
    };

    productions["NewTail"] =
    {
        {
            "[",
            "Expr",
            "]"
        },
        {"EPS"}
    };

    // =====================================
    // Designator
    // =====================================

    productions["Designator"] =
    {
        {
            "ident",
            "DesignatorTail"
        }
    };

    productions["DesignatorTail"] =
    {
        {
            ".",
            "ident",
            "DesignatorTail"
        },

        {
            "[",
            "Expr",
            "]",
            "DesignatorTail"
        },

        {"EPS"}
    };
}