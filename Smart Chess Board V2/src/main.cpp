#include <Arduino.h>

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

void movePiece(String move);
String boardToJSON();

const char* ssid = "WirelessNet";
const char* password = "12345678";

AsyncWebServer server(80);

char board[8][8]=
{
{'r','n','b','q','k','b','n','r'},
{'p','p','p','p','p','p','p','p'},
{' ',' ',' ',' ',' ',' ',' ',' '},
{' ',' ',' ',' ',' ',' ',' ',' '},
{' ',' ',' ',' ',' ',' ',' ',' '},
{' ',' ',' ',' ',' ',' ',' ',' '},
{'P','P','P','P','P','P','P','P'},
{'R','N','B','Q','K','B','N','R'}
};

String serialCommand="";

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>

<head>
<style>

table
{
border-collapse:collapse;
}

td
{
    width:70px;
    height:70px;

    font-size:50px;

    text-align:center;
    vertical-align:middle;

    font-family:
    "Segoe UI Symbol",
    "Arial Unicode MS",
    serif;
}

.white
{
background:#f0d9b5;
}

.black
{
background:#b58863;
}
.whitePiece
{
    color:white;
}

.blackPiece
{
    color:black;
}
</style>
</head>

<body>
<meta charset="UTF-8">
<h1>ESP32 Chess Board</h1>

<table id="board"></table>

<script>

function pieceSymbol(piece)
{
    switch(piece)
    {
        case 'K': return '\u2654';
        case 'Q': return '\u2655';
        case 'R': return '\u2656';
        case 'B': return '\u2657';
        case 'N': return '\u2658';
        case 'P': return '\u2659';

        case 'k': return '\u265A';
        case 'q': return '\u265B';
        case 'r': return '\u265C';
        case 'b': return '\u265D';
        case 'n': return '\u265E';
        case 'p': return '\u265F';

        default: return '';
    }
}
  

function drawBoard(board)
{
let html="";

for(let r=0;r<8;r++)
{
html+="<tr>";

for(let c=0;c<8;c++)
{
let color=((r+c)%2==0)?"white":"black";

let pieceColor =
(board[r][c] === board[r][c].toUpperCase())
? "whitePiece"
: "blackPiece";

html +=
`<td class="${color}">
<span class="${pieceColor}">
${pieceSymbol(board[r][c])}
</span>
</td>`;
}

html+="</tr>";
}

document.getElementById("board").innerHTML=html;
}

function refreshBoard()
{
fetch("/board")
.then(response=>response.json())
.then(data=>drawBoard(data));
}

setInterval(refreshBoard,1000);

refreshBoard();

</script>

</body>
</html>
)rawliteral";

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

    WiFi.begin(ssid,password);

    while(WiFi.status()!=WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    server.on("/",HTTP_GET,
    [](AsyncWebServerRequest *request)
    {
        request->send_P(200,"text/html",index_html);
    });

    server.on("/board",HTTP_GET,
    [](AsyncWebServerRequest *request)
    {
        request->send(200,"application/json",boardToJSON());
    });

    server.begin();

}

void loop() {
  // put your main code here, to run repeatedly:
  while(Serial.available())
    {
        char ch=Serial.read();

        if(ch=='\n')
        {
            serialCommand.trim();

            if(serialCommand.length()==4)
            {
                movePiece(serialCommand);
            }

            serialCommand="";
        }
        else
        {
            serialCommand+=ch;
        }
    }
}



String boardToJSON()
{
    String json="[";

    for(int r=0;r<8;r++)
    {
        json+="[";

        for(int c=0;c<8;c++)
        {
            json+="\"";
            json+=board[r][c];
            json+="\"";

            if(c<7)
                json+=",";
        }

        json+="]";

        if(r<7)
            json+=",";
    }

    json+="]";

    return json;
}

void movePiece(String move)
{
    int fromCol=move[0]-'a';
    int fromRow=8-(move[1]-'0');

    int toCol=move[2]-'a';
    int toRow=8-(move[3]-'0');

    char piece=board[fromRow][fromCol];

    board[fromRow][fromCol]=' ';
    board[toRow][toCol]=piece;

    Serial.print("Move executed: ");
    Serial.println(move);
}

