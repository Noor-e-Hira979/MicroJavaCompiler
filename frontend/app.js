// =========================
// TAB FUNCTION
// =========================

function showTab(tabId, btn)
{
    document.querySelectorAll(".tabContent")
        .forEach(tab =>
        {
            tab.style.display = "none";
        });

    document.querySelectorAll(".tabBtn")
        .forEach(b =>
        {
            b.classList.remove("active");
        });

    const tab =
        document.getElementById(tabId);

    if (tab)
    {
        tab.style.display = "block";
    }

    if (btn)
    {
        btn.classList.add("active");
    }
}

// =========================
// DEFAULT TAB
// =========================

window.onload = function ()
{
    const firstTab =
        document.querySelector(".tabBtn");

    if (firstTab)
    {
        showTab("tokens", firstTab);
    }
};

// =========================
// TREE RENDERER
// =========================

function renderTree(node)
{
    if (!node)
    {
        return "";
    }

    let html =
        `<li>${node.name}`;

    if (
        node.children &&
        node.children.length > 0
    )
    {
        html += "<ul>";

        node.children.forEach(child =>
        {
            html += renderTree(child);
        });

        html += "</ul>";
    }

    html += "</li>";

    return html;
}

// =========================
// TRACE TABLE RENDERER
// =========================

function renderPredictiveTrace(trace)
{
    const traceBody =
        document.getElementById("traceBody");

    if (!traceBody)
    {
        return;
    }

    if (!trace || trace.length === 0)
    {
        traceBody.innerHTML =
        `
        <tr>
            <td colspan="3">
                No predictive trace available.
            </td>
        </tr>
        `;

        return;
    }

    let html = "";

    trace.forEach(row =>
{
    html += `
    <tr>
        <td class="stack-cell">
            ${row.stack || ""}
        </td>

        <td class="input-cell">
            ${row.input || ""}
        </td>

        <td class="action-cell">
            ${row.action || ""}
        </td>
    </tr>
    `;
});

    traceBody.innerHTML = html;
}

// =========================
// COMPILE
// =========================

async function compileCode()
{
    try
    {
        const code =
            document.getElementById(
                "codeArea"
            ).value;

        const parserMode =
            document.getElementById(
                "parserMode"
            ).value;

        const response =
            await fetch(
                "/compile",
                {
                    method: "POST",
                    headers:
                    {
                        "Content-Type":
                            "application/json"
                    },
                    body: JSON.stringify(
                    {
                        code,
                        parserMode
                    })
                }
            );

        const data =
            await response.json();

        console.log(data);

        // =========================
        // TOKENS
        // =========================

        document.getElementById(
            "tokens"
        ).innerHTML =
            "<pre>" +
            JSON.stringify(
                data.tokens || [],
                null,
                2
            ) +
            "</pre>";

        // =========================
        // ERRORS
        // =========================

        document.getElementById(
            "errors"
        ).innerHTML =
            "<pre>" +
            JSON.stringify(
                data.errors || [],
                null,
                2
            ) +
            "</pre>";

        // =========================
        // PARSE TREE
        // =========================

        const treeBox =
            document.getElementById(
                "parseTree"
            );

        if (treeBox)
        {
            if (
                data.tree &&
                typeof data.tree === "object"
            )
            {
                treeBox.innerHTML =
                `
                <ul class="tree-root">
                    ${renderTree(data.tree)}
                </ul>
                `;
            }
            else
            {
                treeBox.innerHTML =
                    "<pre>" +
                    JSON.stringify(
                        data.tree,
                        null,
                        2
                    ) +
                    "</pre>";
            }
        }

        // =========================
        // PREDICTIVE TRACE
        // =========================

        renderPredictiveTrace(
            data.predictiveTrace
        );

        // =========================
        // SLR TRACE
        // =========================

        renderSLRTrace(
            data.slrTrace
        );

        // =========================
        // SLR TABLE
        // =========================

        renderSLRTable(
            data.slrTable
        );

        // =========================
        // STATUS
        // =========================

        document.getElementById(
            "status"
        ).innerText =
            data.status || "Done";

        document.getElementById(
            "tokenCount"
        ).innerText =
            "Tokens: " +
            (
                data.tokens
                    ? data.tokens.length
                    : 0
            );

        document.getElementById(
            "parserStatus"
        ).innerText =
            "Parser: " +
            parserMode.toUpperCase();

        // =========================
        // AUTO TAB SWITCH
        // =========================

        const buttons =
            document.querySelectorAll(
                ".tabBtn"
            );

        if (parserMode === "ll1")
        {
            buttons.forEach(btn =>
            {
                if (
                    btn.textContent.includes(
                        "Predictive"
                    )
                )
                {
                    showTab(
                        "predictiveTrace",
                        btn
                    );
                }
            });
        }
        else if (
            parserMode === "lr" ||
            parserMode === "slr"
        )
        {
            buttons.forEach(btn =>
            {
                if (
                    btn.textContent.includes(
                        "SLR"
                    )
                )
                {
                    showTab(
                        "slrTrace",
                        btn
                    );
                }
            });
        }
        else
        {
            if (buttons.length >= 3)
            {
                showTab(
                    "parseTree",
                    buttons[2]
                );
            }
        }
    }
    catch (err)
    {
        console.error(err);

        document.getElementById(
            "status"
        ).innerText =
            "Error";
    }
}


// =========================
// SLR TRACE RENDERER
// =========================

function renderSLRTrace(trace)
{
    const traceBody =
        document.getElementById(
            "slrTraceBody"
        );

    if (!traceBody)
    {
        return;
    }

    if (!trace || trace.length === 0)
    {
        traceBody.innerHTML =
        `
        <tr>
            <td colspan="3">
                No SLR trace available.
            </td>
        </tr>
        `;

        return;
    }

    let html = "";

    trace.forEach(row =>
    {
        html += `
        <tr>
            <td>${row.state || ""}</td>
            <td>${row.lookahead || ""}</td>
            <td>${row.action || ""}</td>
        </tr>
        `;
    });

    traceBody.innerHTML = html;
}


// =========================
// SLR TABLE RENDERER
// =========================

function renderSLRTable(tableData)
{
    const container =
        document.getElementById(
            "slrTableContainer"
        );

    if (!container)
    {
        return;
    }

    if (!tableData)
    {
        container.innerHTML =
            "No SLR table available.";

        return;
    }

    let html =
    `
    <table class="traceTable">
        <thead>
            <tr>
                <th>State</th>
                <th>Symbol</th>
                <th>Action</th>
            </tr>
        </thead>
        <tbody>
    `;

    if (tableData.action)
    {
        tableData.action.forEach(row =>
        {
            html += `
            <tr>
                <td>${row.state || ""}</td>
                <td>${row.symbol || ""}</td>
                <td>${row.value || ""}</td>
            </tr>
            `;
        });
    }

    html += `
        </tbody>
    </table>
    `;

    container.innerHTML = html;
}


// =========================
// MENU
// =========================

function newFile()
{
    document.getElementById(
        "codeArea"
    ).value = "";

    document.getElementById(
        "console"
    ).innerText =
        "New file created";
}

function clearEditor()
{
    document.getElementById(
        "codeArea"
    ).value = "";
}

function showHelp()
{
    alert(
        "MicroJava Compiler IDE\n\nLexer ✔\nRecursive Descent ✔\nPredictive LL(1) ✔\nSLR Parser ✔"
    );
}


// =========================
// TOOLBAR
// =========================

function stepRun()
{
    document.getElementById(
        "console"
    ).innerText =
        "Step execution mode (coming soon)";
}

function resetAll()
{
    document.getElementById(
        "codeArea"
    ).value = "";

    document.querySelectorAll(
        ".tabContent"
    ).forEach(tab =>
    {
        tab.innerHTML = "";
    });

    document.getElementById(
        "console"
    ).innerText =
        "Reset done";

    document.getElementById(
        "status"
    ).innerText =
        "Ready";

    document.getElementById(
        "tokenCount"
    ).innerText =
        "Tokens: 0";

    const traceBody =
        document.getElementById(
            "traceBody"
        );

    if (traceBody)
    {
        traceBody.innerHTML =
        `
        <tr>
            <td colspan="3">
                Predictive parser trace will appear here.
            </td>
        </tr>
        `;
    }

    const slrTraceBody =
        document.getElementById(
            "slrTraceBody"
        );

    if (slrTraceBody)
    {
        slrTraceBody.innerHTML =
        `
        <tr>
            <td colspan="3">
                SLR trace will appear here.
            </td>
        </tr>
        `;
    }

    const slrTableContainer =
        document.getElementById(
            "slrTableContainer"
        );

    if (slrTableContainer)
    {
        slrTableContainer.innerHTML =
            "SLR table will appear here.";
    }
}
