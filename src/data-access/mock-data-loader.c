#define _XOPEN_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "mock-data-loader.h"
#include "../debug.h"
#include "../models/context.h"
#include "../models/team.h"
#include "../models/data.h"
#include "../models/game.h"
#include "../models/match.h"
#include "../models/player.h"

static void createMockTeams(Context* context);
static Team* createMockTeam(int id, int* gameIDs, int gameNumber, char* name);
static void createMockGames(Context* context);
static Game* createMockGame(int id, int homeTeamID, int guestTeamID, char* timeString, 
    char* location, int* homePlayers, int homePlayerNumber, int* guestPlayers, int guestPlayerNumber,
    int* matchIDs, int matchNumber);
/**
 * Has to be executed after game creation. Does not generate 
 * any matches otherwise!
 */
static void createMockMatches(Context* context);
static void createMatchesOfGame(Context* context, Game* game);
static Array* generateDoublePairings(Context* context, Array* playerIDs);
static Match* generateSingleMatchResult(Context* context, Game* game, int id, int homePlayer, int guestPlayer);
static Match* generateDoubleMatchResult(Context* context, Game* game, int id, DoublePlayers* homePlayers, 
        DoublePlayers* guestPlayers);
static Array* generateSets();
static void generateMockPlayers(Context* context);
static bool alreadyFound(Array* array, int toFind);

void loadMockData(Context* context) {
    context->data = malloc(sizeof(Data));
    createMockTeams(context);
    createMockGames(context);
    createMockMatches(context);
    generateMockPlayers(context);
}

static void createMockTeams(Context* context) {
    Data* data = context->data;
    data->teams = array_create();

    int team1GameIDs[] = {1, 2, 3};
    int team1GameNumber = sizeof(team1GameIDs) / sizeof(int);
    Team* team1 = createMockTeam(1, team1GameIDs, team1GameNumber, "Team 1");
    array_add(data->teams, team1);

    int team2GameIDs[] = {1, 4, 5};
    int team2GameNumber = sizeof(team2GameIDs) / sizeof(int);
    Team* team2 = createMockTeam(2, team2GameIDs, team2GameNumber, "Team 2");
    array_add(data->teams, team2);

    int team3GameIDs[] = {2, 4, 6};
    int team3GameNumber = sizeof(team3GameIDs) / sizeof(int);
    Team* team3 = createMockTeam(3, team3GameIDs, team3GameNumber, "Team 3");
    array_add(data->teams, team3);

    int team4GameIDs[] = {3, 5, 6};
    int team4GameNumber = sizeof(team4GameIDs) / sizeof(int);
    Team* team4 = createMockTeam(4, team4GameIDs, team4GameNumber, "Team 4");
    array_add(data->teams, team4);
}

static Team* createMockTeam(int id, int* gameIDs, int gameNumber, char* name) {
    Team* team = malloc(sizeof(team));
    team->id = id;
    team->name = malloc(strlen(name));
    strcpy(team->name, name);
    team->games = array_create();
    int* gameID;
    for (int i = 0; i < gameNumber; ++i) {
        gameID = malloc(sizeof(int));
        *gameID = gameIDs[i];
        array_add(team->games, gameID);
    }
    return team;
}

static void createMockGames(Context* context) {
    Data* data = context->data;
    Array* games = array_create();

    // game one (Team 1 : Team 2)
    int gameID = 1;
    int homeTeamID = 1;
    int guestTeamID = 2;
    char* timeString = "2026/11/30 19:30";
    char* location = "Platte auf dem Schulhof";
    int homePlayers[] = {1, 2, 3, 4, 5, 6};
    int homePlayerNumber = sizeof(homePlayers) / sizeof(int);
    int guestPlayers[] = {7, 8, 9, 10, 11, 12};
    int guestPlayerNumber = sizeof(guestPlayers) / sizeof(int);
    int matchIDs[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    int matchNumber = sizeof(matchIDs) / sizeof(int);
    Game* game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            homePlayers, homePlayerNumber, guestPlayers, guestPlayerNumber, matchIDs, matchNumber);
    array_add(games, game);

    // game two (Team 1 : Team 3)
    gameID = 2;
    homeTeamID = 3;
    guestTeamID = 1;
    timeString = "2026/12/06 19:00";
    location = "Turnhalle 25. GS";
    for (int i = 0; i < 15; ++i) {
        matchIDs[i] = i + 16;
    }
    for (int i = 0; i < 6; ++i) {
        homePlayers[i] = i + 1;
        guestPlayers[i] = i + 13;
    }
    game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            homePlayers, homePlayerNumber, guestPlayers, guestPlayerNumber, matchIDs, matchNumber);
    array_add(games, game);
            
    // game three (Team 1 : Team 4) lies in the future
    gameID = 3;
    homeTeamID = 1;
    guestTeamID = 4;
    timeString = "2027/02/05 18:30";
    location = "Knobisthan";
    int emptyArray[] = {};
    game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            emptyArray, 0, emptyArray, 0, emptyArray, 0);
    array_add(games, game);

    // game four (Team 2 : Team 3) lies in the future
    gameID = 4;
    homeTeamID = 2;
    guestTeamID = 3;
    timeString = "2027/01/31 19:00";
    location = "Turnhalle 88. OS";
    game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            emptyArray, 0, emptyArray, 0, emptyArray, 0);
    array_add(games, game);

    // game five (Team 2 : Team 4)
    gameID = 5;
    homeTeamID = 2;
    guestTeamID = 4;
    timeString = "2026/11/06 19:00";
    location = "Turnhalle 42. GS";
    for (int i = 0; i < 15; ++i) {
        matchIDs[i] = i + 76;
    }
    for (int i = 0; i < 6; ++i) {
        homePlayers[i] = i + 7;
        guestPlayers[i] = i + 19;
    }
    game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            homePlayers, homePlayerNumber, guestPlayers, guestPlayerNumber, matchIDs, matchNumber);
    array_add(games, game);

    // game six (Team 3 : Team 4) lies in the future
    gameID = 6;
    homeTeamID = 4;
    guestTeamID = 3;
    timeString = "2027/02/01 19:00";
    location = "Turnhalle 88. OS";
    game = createMockGame(gameID, homeTeamID, guestTeamID, timeString, location, 
            emptyArray, 0, emptyArray, 0, emptyArray, 0);
    array_add(games, game);

    data->games = games;
}

static Game* createMockGame(int id, int homeTeamID, int guestTeamID, char* timeString, 
        char* location, int* homePlayers, int homePlayerNumber, int* guestPlayers, 
        int guestPlayerNumber, int* matchIDs, int matchNumber) {
    struct tm rawTime;
    strptime(timeString, "%Y/%m/%d %H:%M", &rawTime);    
    rawTime.tm_sec = 0; // this is important because otherwise it will result in bullshit values. 
                        // strptime only touches members of this struct that are specified in the
                        // format string. Second is not in there therefore there are random long
                        // values.
    time_t dateTime = mktime(&rawTime);

    char* persistingLocation = malloc(strlen(location));
    strcpy(persistingLocation, location);

    Array* persistingHomePlayers = array_create();
    for (int i_homePlayers = 0; i_homePlayers < homePlayerNumber; ++i_homePlayers) {
        int* homePlayerID = malloc(sizeof(int));
        *homePlayerID = homePlayers[i_homePlayers];
        array_add(persistingHomePlayers, homePlayerID);
    }

    Array* persistingGuestPlayers = array_create();
    for (int i_guestPlayers = 0; i_guestPlayers < guestPlayerNumber; ++i_guestPlayers) {
        int* guestPlayerID = malloc(sizeof(int));
        *guestPlayerID = guestPlayers[i_guestPlayers];
        array_add(persistingGuestPlayers, guestPlayerID);
    }

    Array* persitingMatches = array_create();
    for (int i_match = 0; i_match < matchNumber; ++i_match) {
        int* matchID = malloc(sizeof(int));
        *matchID = matchIDs[i_match];
        array_add(persitingMatches, matchID);
    }

    Game* game = malloc(sizeof(Game));
    game->id = id;
    game->homeTeamID = homeTeamID;
    game->guestTeamID = guestTeamID;
    game->dateTime = dateTime;
    game->location = persistingLocation;
    game->homePlayerIDs = persistingHomePlayers;
    game->guestPlayerIDs = persistingGuestPlayers;
    game->matchIDs = persitingMatches;
    return game;
}

static void createMockMatches(Context* context) {
    Data* data = context->data;
    Array* games = data->games;
    data->matches = array_create();

    const int gameNumber = array_size(games);
    const time_t currentTime = time(NULL);

    for (int i_game = 0; i_game < gameNumber; ++i_game) {
        Game* game = array_get(games, i_game);
        double timeDiff = difftime(currentTime, game->dateTime);
        if (currentTime > game->dateTime) {
            createMatchesOfGame(context, game);
        }
    }
}

static void createMatchesOfGame(Context* context, Game* game) {
    DEBUG_PRINT("Creating Matches for game: %d\n", game->id);

    Array* matches = context->data->matches;

    Array* homeDoubles = generateDoublePairings(context, game->homePlayerIDs);
    Array* guestDoubles = generateDoublePairings(context, game->guestPlayerIDs);

    // doubles
    int homeDoubleOrder[] = {0, 1, 2};
    int guestDoubleOrder[] = {1, 0, 2};
    for (int i_double = 0; i_double < 3; ++i_double) {
        int id = *(int*) array_get(game->matchIDs, i_double);
        DoublePlayers* home = array_get(homeDoubles, homeDoubleOrder[i_double]);
        DoublePlayers* guest = array_get(guestDoubles, guestDoubleOrder[i_double]);
        Match* matchResult = generateDoubleMatchResult(context, game, id, home, guest);
        array_add(matches, matchResult);
    }

    // singles
    int homeSingleOrder[] = {0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5};
    int guestSingleOrder[] = {1, 0, 3, 2, 5, 4, 0, 1, 2, 3, 4, 5};
    for (int i_single = 0; i_single < 12; ++i_single) {
        int id = *(int*) array_get(game->matchIDs, i_single + 3);
        int home = *(int*) array_get(game->homePlayerIDs, homeSingleOrder[i_single]);
        int guest = *(int*) array_get(game->guestPlayerIDs, guestSingleOrder[i_single]);
        Match* matchResult = generateSingleMatchResult(context, game, id, home, guest);
        array_add(matches, matchResult);
    }

    array_delete(homeDoubles);
    array_delete(guestDoubles);
}

static Array* generateDoublePairings(Context* context, Array* playerIDs) {
    int usedIds[6];
    int currentIndex = 0;

    Array* doubles = array_create();

    // double one
    DoublePlayers* doubleOne = malloc(sizeof(DoublePlayers));
    {
        int firstIndex = rand() % 6;
        int secondIndex;
        do {
            secondIndex = rand() % 6;
        } while (firstIndex == secondIndex);
        doubleOne->playerOneID = *(int*) array_get(playerIDs, firstIndex);
        doubleOne->playerTwoID = *(int*) array_get(playerIDs, secondIndex);
        usedIds[currentIndex++] = doubleOne->playerOneID;
        usedIds[currentIndex++] = doubleOne->playerTwoID;
    }

    DoublePlayers* doubleTwo = malloc(sizeof(DoublePlayers));
    bool isFirstPlayer = true;
    for (int i_player = 0; i_player < array_size(playerIDs); ++i_player) {
        int playerID = *(int*) array_get(playerIDs, i_player);
        bool isUsed = false;
        for (int i_usedId = 0; i_usedId < currentIndex; ++i_usedId) {
            int usedID = usedIds[i_usedId];
            if (playerID == usedID) {
                isUsed = true;
                break;
            }
        }
        if (!isUsed && isFirstPlayer) {
            doubleTwo->playerOneID = playerID;
            usedIds[currentIndex++] = playerID;
            isFirstPlayer = false;
            continue;
        }
        if (!isUsed && !isFirstPlayer) {
            doubleTwo->playerTwoID = playerID;
            usedIds[currentIndex++] = playerID;
            break;
        }
    }

    DoublePlayers* doubleThree = malloc(sizeof(DoublePlayers));
    isFirstPlayer = true;
    for (int i_player = 0; i_player < array_size(playerIDs); ++i_player) {
        int playerID = *(int*) array_get(playerIDs, i_player);
        bool isUsed = false;
        for (int i_usedId = 0; i_usedId < currentIndex; ++i_usedId) {
            int usedID = usedIds[i_usedId];
            if (playerID == usedID) {
                isUsed = true;
                break;
            }
        }
        if (!isUsed && isFirstPlayer) {
            doubleThree->playerOneID = playerID;
            usedIds[currentIndex++] = playerID;
            isFirstPlayer = false;
            continue;
        }
        if (!isUsed && !isFirstPlayer) {
            doubleThree->playerTwoID = playerID;
            usedIds[currentIndex++] = playerID;
            break;
        }
    }

    array_add(doubles, doubleOne);
    array_add(doubles, doubleTwo);
    array_add(doubles, doubleThree);
    return doubles;
}

static Match* generateSingleMatchResult(Context* context, Game* game, int id, int homePlayer, int guestPlayer) {
    Match* result = malloc(sizeof(Match));
    result->id = id;
    result->home.playerId = homePlayer;
    result->guest.playerId = guestPlayer;
    result->type = SINGLE;
    result->sets = generateSets();
    return result;
}

static Match* generateDoubleMatchResult(Context* context, Game* game, int id, DoublePlayers* homePlayers, 
        DoublePlayers* guestPlayers) {
    Match* result = malloc(sizeof(Match));
    result->id = id;
    result->home.doublePlayers = homePlayers;
    result->guest.doublePlayers = guestPlayers;
    result->type = DOUBLE;
    result->sets = generateSets();
    return result;
}

static Array* generateSets() {
    Array* sets = array_create();
    
    int homeSets = 0;
    int guestSets = 0;

    while (homeSets < 3 && guestSets < 3) {
        int winnerPoints = rand() % 20;
        winnerPoints = (11 <= winnerPoints) ? winnerPoints : 11;
        int looserPoints = (11 < winnerPoints) ? winnerPoints - 2 : rand() % 10;
        bool hasHomeTeamWon = rand() % 2;

        MatchSet* set = malloc(sizeof(MatchSet));
        if (hasHomeTeamWon) {
            set->homePoints = winnerPoints;
            set->guestPoints = looserPoints;
            ++homeSets;
        } else {
            set->homePoints = looserPoints;
            set->guestPoints = winnerPoints;
            ++guestSets;
        }
        array_add(sets, set);
    }
    return sets;
}

static void generateMockPlayers(Context* context) {
    context->data->players = array_create();
    
    char* firstNames[] = {"Peter", "Petra", "Karl Heinz", "Zwieback", "Backstein", "Nach", "Lululu"};
    int numberFirstNames = sizeof(firstNames) / sizeof(char*);

    Array* persistingFirstNames = array_create();
    for (int i_firstNames = 0; i_firstNames < numberFirstNames; ++i_firstNames) {
        char* current = firstNames[i_firstNames];
        char* persist = malloc(strlen(current));
        strcpy(persist, current);
        array_add(persistingFirstNames, persist);
    }

    char* lastNames[] = {"Soßenbäcker", "Dosenöffner", "Maggisthan", "Hustensaft", 
            "Hausschuh", "nach Hause"};
    int numberLastNames = sizeof(lastNames) / sizeof(char*);
    Array* persistingLastNames = array_create();
    for (int i_lastNames = 0; i_lastNames < numberLastNames; ++i_lastNames) {
        char* current = lastNames[i_lastNames];
        char* persist = malloc(strlen(current));
        strcpy(persist, current);
        array_add(persistingLastNames, persist);
    }

    // get all unique player ids out of every existing match
    Array* matches = context->data->matches;
    Array* existingIDs = array_create();
    int numberOfMatches = array_size(matches);
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        int toCheck[4];
        int amount = 0;
        if (SINGLE == match->type) {
            toCheck[amount++] = match->home.playerId;
            toCheck[amount++] = match->guest.playerId;
        } else if (DOUBLE == match->type) {
            toCheck[amount++] = match->home.doublePlayers->playerOneID;
            toCheck[amount++] = match->home.doublePlayers->playerTwoID;
            toCheck[amount++] = match->guest.doublePlayers->playerOneID;
            toCheck[amount++] = match->guest.doublePlayers->playerTwoID;
        }
        for (int i_toCheck = 0; i_toCheck < amount; ++i_toCheck) {
            int id = toCheck[i_toCheck];
            if (!alreadyFound(existingIDs, id)) {
                int* persistingID = malloc(sizeof(int));
                *persistingID = id;
                array_add(existingIDs, persistingID);
            }
        }
    }

    // create players
    int numberOfPlayers = array_size(existingIDs);
    for (int i_player = 0; i_player < numberOfPlayers; ++i_player) {
        int* id = array_get(existingIDs, i_player);
        Player* player = malloc(sizeof(Player));
        player->id = *id;
        player->firstName = array_get(persistingFirstNames, rand() % numberFirstNames);
        player->lastName = array_get(persistingLastNames, rand() % numberLastNames);
        array_add(context->data->players, player);
        free(id);
    }
    array_delete(existingIDs);
    array_delete(persistingFirstNames);
    array_delete(persistingLastNames);
}

static bool alreadyFound(Array* array, int toFind) {
    int size = array_size(array);
    for (int i_array = 0; i_array < size; ++i_array) {
        int* value = array_get(array, i_array);
        if (*value == toFind) {
            return true;
        }
    }
    return false;
}
