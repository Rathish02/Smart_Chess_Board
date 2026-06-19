#include <Arduino.h>

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

void movePiece(String move);
String boardToJSON();

const char* ssid = "vivo1951";
const char* password = "1Rathish";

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
td img
{
    display:block;
    margin:auto;
    width:60px;
    height:60px;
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

    return pieces[piece] || null;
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

let image = pieceImage(board[r][c]);

html += `<td class="${color}">`;

if(image)
{
    html += `<img src="${image}" width="60" height="60">`;
}

html += `</td>`;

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

