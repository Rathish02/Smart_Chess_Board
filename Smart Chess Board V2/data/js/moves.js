/******************************************************************************
 * ESP32 Smart Chess Board
 * moves.js
 *
 * Responsible for:
 *  - Reading move history from ESP32
 *  - Building the move table
 *  - Updating the move history panel
 ******************************************************************************/

/*----------------------------------------------------------
    Draw Move History Table
----------------------------------------------------------*/
function drawMoveHistory(moveList)
{
    let html = "";

    html += `
    <table class="moveTable">

        <thead>

            <tr>
                <th>#</th>
                <th>White</th>
                <th>Black</th>
            </tr>

        </thead>

        <tbody>
    `;

    let moveNumber = 1;

    for(let i = 0; i < moveList.length; i += 2)
    {
        const whiteMove = moveList[i] || "";
        const blackMove = moveList[i + 1] || "";

        html += `
        <tr>
            <td>${moveNumber}</td>
            <td>${whiteMove}</td>
            <td>${blackMove}</td>
        </tr>
        `;

        moveNumber++;
    }

    html += `
        </tbody>
    </table>
    `;

    document.getElementById("moveLog").innerHTML = html;
}

/*----------------------------------------------------------
    Read Move History from ESP32
----------------------------------------------------------*/
function refreshMoves()
{
    fetch("/moves")

    .then(response =>
    {
        if(!response.ok)
            throw new Error("Failed to fetch moves");

        return response.json();
    })

    .then(moveList =>
    {
        drawMoveHistory(moveList);

        autoScrollMoveHistory();
    })

    .catch(error =>
    {
        console.error("Move History Error :", error);
    });
}

/*----------------------------------------------------------
    Automatically Scroll to Latest Move
----------------------------------------------------------*/
function autoScrollMoveHistory()
{
    const moveLog = document.getElementById("moveLog");

    moveLog.scrollTop = moveLog.scrollHeight;
}