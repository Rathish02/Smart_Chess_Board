/******************************************************************************
 * ESP32 Smart Chess Board
 * board.js
 *
 * Responsible for:
 *  - Piece image mapping
 *  - Drawing the chess board
 *  - Refreshing board from ESP32
 ******************************************************************************/

/*----------------------------------------------------------
    Returns image URL for a chess piece
----------------------------------------------------------*/
function pieceImage(piece)
{
    const pieces =
    {
        // White Pieces
        'K': 'https://upload.wikimedia.org/wikipedia/commons/4/42/Chess_klt45.svg',
        'Q': 'https://upload.wikimedia.org/wikipedia/commons/1/15/Chess_qlt45.svg',
        'R': 'https://upload.wikimedia.org/wikipedia/commons/7/72/Chess_rlt45.svg',
        'B': 'https://upload.wikimedia.org/wikipedia/commons/b/b1/Chess_blt45.svg',
        'N': 'https://upload.wikimedia.org/wikipedia/commons/7/70/Chess_nlt45.svg',
        'P': 'https://upload.wikimedia.org/wikipedia/commons/4/45/Chess_plt45.svg',

        // Black Pieces
        'k': 'https://upload.wikimedia.org/wikipedia/commons/f/f0/Chess_kdt45.svg',
        'q': 'https://upload.wikimedia.org/wikipedia/commons/4/47/Chess_qdt45.svg',
        'r': 'https://upload.wikimedia.org/wikipedia/commons/f/ff/Chess_rdt45.svg',
        'b': 'https://upload.wikimedia.org/wikipedia/commons/9/98/Chess_bdt45.svg',
        'n': 'https://upload.wikimedia.org/wikipedia/commons/e/ef/Chess_ndt45.svg',
        'p': 'https://upload.wikimedia.org/wikipedia/commons/c/c7/Chess_pdt45.svg'
    };

    return pieces[piece] || "";
}

/*----------------------------------------------------------
    Draw Complete Chess Board
----------------------------------------------------------*/
function drawBoard(board, lastMove)
{
    let html = "";

    const files = ['a','b','c','d','e','f','g','h'];

    for(let row = 0; row < 8; row++)
    {
        html += "<tr>";

        for(let col = 0; col < 8; col++)
        {
            const squareColor =
                ((row + col) % 2 === 0)
                ? "white"
                : "black";

            // Highlight current square if it is part of the last move
            let highlight = "";

            if(lastMove &&
               (
                   (row === lastMove.fromRow && col === lastMove.fromCol) ||
                   (row === lastMove.toRow   && col === lastMove.toCol)
               ))
            {
                highlight = " lastMove";
            }

            const image = pieceImage(board[row][col]);

            html += `
            <td class="${squareColor}${highlight}">

                ${image ?
                    `<img src="${image}" draggable="false">`
                    : ""}

                ${row == 7 ?
                    `<span class="fileLabel">${files[col]}</span>`
                    : ""}

                ${col == 0 ?
                    `<span class="rankLabel">${8-row}</span>`
                    : ""}

            </td>`;
        }

        html += "</tr>";
    }

    document.getElementById("board").innerHTML = html;
}

/*----------------------------------------------------------
    Read Latest Board from ESP32
----------------------------------------------------------*/
function refreshBoard()
{
    fetch("/board")
        .then(response => response.json())
        .then(data =>
        {
            drawBoard(data.board, data.lastMove);
        });
}