#include "WebPage.h"
#include "ChessBoard.h"

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include "GameStatus.h"

WebServer server(80);

const char* ssid = "vivo1951";
const char* password = "1Rathish";

extern char board[8][8];

String moveCounterToJSON()
{
    String json = "{";

    json += "\"moveCounter\":";
    json += String(moveCounter);

    json += "}";

    return json;
}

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

    server.on("/", HTTP_GET, []()
    {
        File file = LittleFS.open("/index.html", "r");

         if(!file)
        {
            server.send(404, "text/plain", "index.html not found");
            return;
        }

        server.streamFile(file, "text/html");

        file.close();
    });

    server.serveStatic("/css", LittleFS, "/css");
    server.serveStatic("/js", LittleFS, "/js");
    //server.serveStatic("/images", LittleFS, "/images");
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
    // Move counter JSON
    //--------------------------------------

    server.on("/moveCounter", HTTP_GET, []()
    {
        server.send(
        200,
        "application/json",
        moveCounterToJSON());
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

    server.on("/status", HTTP_GET, []()
    {
        server.send(
        200,
        "application/json",
        gameStatusToJSON());
    });

    //--------------------------------------

    server.begin();

    Serial.println("HTTP Server Started");
}