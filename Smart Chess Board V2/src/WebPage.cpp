#include "WebPage.h"
#include "ChessBoard.h"

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

WebServer server(80);

const char* ssid = "vivo1951";
const char* password = "1Rathish";

extern char board[8][8];

void setupWebServer()
{
    if(!LittleFS.begin(true))
{
    Serial.println("LittleFS Mount Failed");
    return;
}

    WiFi.mode(WIFI_STA);

    WiFi.begin(ssid,password);

    Serial.print("Connecting to WiFi");

    while(WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi Connected");

    Serial.print("IP Address : ");
    Serial.println(WiFi.localIP());

    //--------------------------------------
    // Home page
    //--------------------------------------

    server.on("/",
    HTTP_GET,
    []()
    {
        String html = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta charset="UTF-8">

<title>ESP32 Smart Chess Board</title>

<style>

body
{
    font-family: Arial;
}

.container
{
    display:flex;
    gap:100px;
}

.white
{
    background:#f0d9b5;
}

.black
{
    background:#b58863;
}

td
{
    width:60px;
    height:60px;

    background-color:white;

    text-align:center;
    vertical-align:middle;

    padding:0;
}

.sidebar
{
    width:200px;
}

.moveTable
{
    width:100%;

    border-collapse:collapse;

    font-size:20px;
}

.moveTable th
{
    background:#dcdcdc;

    padding:10px;

    text-align:center;
}

.moveTable td
{
    padding:8px;

    text-align:center;

    height:35px;
}

.moveTable tr:nth-child(even)
{
    background:#f4f4f4;
}
.moveTable tr:hover
{
    background:#d8e8ff;
}
</style>

</head>

<body>

<h1>ESP32 Smart Chess Board</h1>

<div class="container">

    <table id="board">
    </table>

    <div class="sidebar">

        <h2>Moves</h2>

        <div id="moveLog">
        </div>

    </div>

</div>

<script>

function pieceImage(piece)
{
    const pieces =
    {
       'K':'https://upload.wikimedia.org/wikipedia/commons/4/42/Chess_klt45.svg',
        'Q':'https://upload.wikimedia.org/wikipedia/commons/1/15/Chess_qlt45.svg',
        'R':'https://upload.wikimedia.org/wikipedia/commons/7/72/Chess_rlt45.svg',
        'B':'https://upload.wikimedia.org/wikipedia/commons/b/b1/Chess_blt45.svg',
        'N':'https://upload.wikimedia.org/wikipedia/commons/7/70/Chess_nlt45.svg',
        'P':'https://upload.wikimedia.org/wikipedia/commons/4/45/Chess_plt45.svg',

        'k':'https://upload.wikimedia.org/wikipedia/commons/f/f0/Chess_kdt45.svg',
        'q':'https://upload.wikimedia.org/wikipedia/commons/4/47/Chess_qdt45.svg',
        'r':'https://upload.wikimedia.org/wikipedia/commons/f/ff/Chess_rdt45.svg',
        'b':'https://upload.wikimedia.org/wikipedia/commons/9/98/Chess_bdt45.svg',
        'n':'https://upload.wikimedia.org/wikipedia/commons/e/ef/Chess_ndt45.svg',
        'p':'https://upload.wikimedia.org/wikipedia/commons/c/c7/Chess_pdt45.svg'
    };

    return pieces[piece] || "";
}

function drawBoard(board)
{
    let html = "";

    for(let r=0;r<8;r++)
    {
        html += "<tr>";

        for(let c=0;c<8;c++)
        {
            let color =
                ((r+c)%2==0)
                ? "white"
                : "black";

            let image =
                pieceImage(board[r][c]);

            html += `
            <td class="${color}">
            ${image ?
            `<img src="${image}">`
            : ""}
            </td>`;
        }

        html += "</tr>";
    }

    document
        .getElementById("board")
        .innerHTML = html;
}
function refreshMoves()
{
    fetch("/moves")

    .then(response => response.json())

    .then(data =>
    {
        let html = "";

        html += `
        <table class="moveTable">
        <tr>
            <th>#</th>
            <th>White</th>
            <th>Black</th>
        </tr>
        `;

        let moveNumber = 1;

        for(let i=0;i<data.length;i+=2)
        {
            let whiteMove = data[i];

            let blackMove = "";

            if(i+1 < data.length)
                blackMove = data[i+1];

            html += `
            <tr>
                <td>${moveNumber}</td>
                <td>${whiteMove}</td>
                <td>${blackMove}</td>
            </tr>
            `;

            moveNumber++;
        }

        html += "</table>";

        document
        .getElementById("moveLog")
        .innerHTML = html;
    });
}
function refreshBoard()
{
    fetch("/board")
    .then(response=>response.json())
    .then(data=>drawBoard(data));
}

setInterval(refreshBoard,500);
setInterval(refreshMoves,500);

refreshBoard();
refreshMoves();

</script>

</body>

</html>

)rawliteral";

        server.send(200,"text/html",html);
    });

    //--------------------------------------
    // Board JSON
    //--------------------------------------

    server.on("/board",
    HTTP_GET,
    []()
    {
        server.send(
            200,
            "application/json",
            boardToJSON());
    });

    //--------------------------------------
    // Move history JSON
    //--------------------------------------

    server.on("/moves",
    HTTP_GET,
    []()
    {
        server.send(
            200,
            "application/json",
            moveHistoryToJSON());
    });

    //--------------------------------------
    // Reset game
    //--------------------------------------

    server.on("/reset",
    HTTP_GET,
    []()
    {
        initBoard();

        server.send(
            200,
            "text/plain",
            "Board Reset");
    });


    //--------------------------------------

    server.begin();

    Serial.println("HTTP Server Started");
}