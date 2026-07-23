/******************************************************************************
 * ESP32 Smart Chess Board
 * main.js
 *
 * Responsible for:
 *  - Initializing the webpage
 *  - Starting periodic refresh tasks
 ******************************************************************************/

/*----------------------------------------------------------
    Refresh Interval (milliseconds)
----------------------------------------------------------*/
const REFRESH_INTERVAL = 500;
let lastMoveCounter = -1;

function checkForMove()
{
    fetch("/moveCounter")
    .then(response => response.json())
    .then(data =>
    {
        if(data.moveCounter !== lastMoveCounter)
        {
            lastMoveCounter = data.moveCounter;

            refreshBoard();
            refreshMoves();
            refreshGameStatus();
        }
    })
    .catch(error =>
    {
        console.log(error);
    });
}

function refreshGameStatus()
{
    fetch("/status")
    .then(response => response.json())
    .then(data =>
    {
        if(data.gameOver)
        {
            showGameResult(data.winner, data.reason);
        }
    });
}

/*----------------------------------------------------------
    Initialize Application
----------------------------------------------------------*/
function initializeApplication()
{
    Promise.all([
        refreshBoard(),
        refreshMoves(),
        refreshGameStatus()
    ])
    .then(() =>
    {
        fetch("/moveCounter")
        .then(response => response.json())
        .then(data =>
        {
            lastMoveCounter = data.moveCounter;

            setInterval(checkForMove, 200);
        });
    });
}

window.onload = initializeApplication;

/*----------------------------------------------------------
    Wait until page is fully loaded
----------------------------------------------------------*/
window.onload = function ()
{
       refreshBoard();
    refreshMoves();
    refreshGameStatus();

    checkForMove();

    setInterval(checkForMove, 200);
    //initializeApplication();
};