//-----------------------------------------------------
// Piece image
//-----------------------------------------------------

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

//-----------------------------------------------------
// Draw board
//-----------------------------------------------------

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

//-----------------------------------------------------
// Refresh board
//-----------------------------------------------------

function refreshBoard()
{
    fetch("/board")

    .then(response=>response.json())

    .then(data=>
    {
        drawBoard(data);
    });
}

//-----------------------------------------------------
// Refresh move history
//-----------------------------------------------------

function refreshMoves()
{
    fetch("/moves")

    .then(response=>response.json())

    .then(data=>
    {
        let html = "";

        for(let i=0;i<data.length;i++)
        {
            html +=
            `<div class="moveEntry">
            ${i+1}. ${data[i]}
            </div>`;
        }

        document
            .getElementById("moveLog")
            .innerHTML = html;
    });
}

//-----------------------------------------------------
// Periodic refresh
//-----------------------------------------------------

setInterval(
function()
{
    refreshBoard();

    refreshMoves();

},
500);

refreshBoard();

refreshMoves();