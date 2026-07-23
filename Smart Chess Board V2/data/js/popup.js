/******************************************************************************
 * popup.js
 ******************************************************************************/

function showGameResult(winner, reason)
{
    const modal = document.getElementById("gameResultModal");

    const title = document.getElementById("resultTitle");

    const resultReason = document.getElementById("resultReason");

    const icon = document.getElementById("resultIcon");

    if(winner === "White")
    {
        title.innerHTML = "White Wins";

        icon.innerHTML = "♔";
    }
    else if(winner === "Black")
    {
        title.innerHTML = "Black Wins";

        icon.innerHTML = "♚";
    }
    else
    {
        title.innerHTML = "Draw";

        icon.innerHTML = "🤝";
    }

    resultReason.innerHTML = reason;

    modal.style.display = "flex";
}

function closeGameResult()
{
    document.getElementById("gameResultModal").style.display = "none";
}