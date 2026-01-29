#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <sstream>

using namespace std;

struct Player {
    string name;
    int runs, balls;
    bool out;
    Player() : name(""), runs(0), balls(0), out(false) {}
    Player(const string &n) : name(n), runs(0), balls(0), out(false) {}
};

struct Bowler {
    string name;
    int runsConceded, ballsBowled, wickets;
    Bowler() : name(""), runsConceded(0), ballsBowled(0), wickets(0) {}
    Bowler(const string &n) : name(n), runsConceded(0), ballsBowled(0), wickets(0) {}
};

struct Team {
    string name;
    vector<Player> players;
    vector<Bowler> bowlers;
    int totalRuns, totalWickets, completedBalls, oversLimit;
    Team() : totalRuns(0), totalWickets(0), completedBalls(0), oversLimit(0) {}
};

void processEvent(Team &bat, Team &bowl, const string &ev,
                  size_t &striker, size_t &nonStriker, size_t &nextBat)
{
    string e = ev;
    e.erase(remove(e.begin(), e.end(), ' '), e.end());

    size_t bowlerIndex = (bat.completedBalls / 6) % bowl.bowlers.size();
    Bowler &B = bowl.bowlers[bowlerIndex];

    if (e == "NB" || (e.size()>=3 && e.substr(0,3)=="NB:")) {
        bat.totalRuns += 1;
        B.runsConceded += 1;
        if (e.size() > 3) {
            int x = atoi(e.substr(3).c_str());
            bat.totalRuns += x;
            B.runsConceded += x;
        }
        return;
    }

    if (e == "WD" || (e.size()>=3 && e.substr(0,3)=="WD:")) {
        bat.totalRuns += 1;
        B.runsConceded += 1;
        if (e.size() > 3) {
            int x = atoi(e.substr(3).c_str());
            bat.totalRuns += x;
            B.runsConceded += x;
        }
        return;
    }

    if (e == "W") {
        bat.completedBalls++;
        bat.totalWickets++;
        if (striker < bat.players.size()) bat.players[striker].balls++;
        if (striker < bat.players.size()) bat.players[striker].out = true;
        B.ballsBowled++;
        B.wickets++;
        if (nextBat < bat.players.size()) striker = nextBat++;
        if (bat.completedBalls % 6 == 0) swap(striker, nonStriker);
        return;
    }

    int runs = atoi(e.c_str());
    bat.completedBalls++;
    bat.totalRuns += runs;
    if (striker < bat.players.size()) {
        bat.players[striker].runs += runs;
        bat.players[striker].balls++;
    }
    B.runsConceded += runs;
    B.ballsBowled++;
    if (runs % 2 == 1) swap(striker, nonStriker);
    if (bat.completedBalls % 6 == 0) swap(striker, nonStriker);
}

void displayScore(const Team &t)
{
    cout << "\n===== " << t.name << " Scoreboard =====" << endl;
    cout << "Score: " << t.totalRuns << "/" << t.totalWickets
         << " (Overs: " << t.completedBalls/6 << "." << t.completedBalls%6 << ")" << endl << endl;

    cout << left << setw(20) << "Player"
         << setw(8)  << "Runs"
         << setw(8)  << "Balls"
         << setw(8)  << "Out" << endl;

    for (size_t i = 0; i < t.players.size(); i++) {
        cout << left << setw(20) << t.players[i].name
             << setw(8)  << t.players[i].runs
             << setw(8)  << t.players[i].balls
             << setw(8)  << (t.players[i].out ? "Yes" : "No") << endl;
    }
    cout << endl;
}

vector<string> tokenizeLine(const string &line) {
    vector<string> tokens;
    istringstream iss(line);
    string tok;
    while (iss >> tok) tokens.push_back(tok);
    return tokens;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "Cricket Scoreboard" << endl;

    for (int tc = 1; tc <= 4; tc++) {

        cout << "\n================== Test Case " << tc << " ==================" << endl;

        Team T1, T2;

        cout << "Enter details:" << endl;

        // read team names with getline so spaces allowed
        cout << "Enter Team 1 name: " << flush;
        string line;
        getline(cin, line);
        if (line.size() == 0) getline(cin, line); // handle leftover newline
        T1.name = line;

        cout << "Enter Team 2 name: " << flush;
        getline(cin, T2.name);

        cout << "\nEnter 11 player names for " << T1.name << " (one per line):" << endl;
        for (int i=0; i<11; i++) {
            string pname;
            cout << "Player " << (i+1) << ": " << flush;
            getline(cin, pname);
            if (pname.size() == 0) { i--; continue; } // force non-empty
            T1.players.push_back(Player(pname));
        }

        cout << "\nEnter 11 player names for " << T2.name << " :" << endl;
        for (int i=0; i<11; i++) {
            string pname;
            cout << "Player " << (i+1) << ": " << flush;
            getline(cin, pname);
            if (pname.size() == 0) { i--; continue; }
            T2.players.push_back(Player(pname));
        }

        // bowlers
        T1.bowlers.push_back(Bowler("Bowler1"));
        T1.bowlers.push_back(Bowler("Bowler2"));
        T1.bowlers.push_back(Bowler("Bowler3"));
        T2.bowlers.push_back(Bowler("Bowler1"));
        T2.bowlers.push_back(Bowler("Bowler2"));
        T2.bowlers.push_back(Bowler("Bowler3"));

        cout << "\nEnter number of overs: " << flush;
        int overs;
        string tmp;
        getline(cin, tmp);
        if (tmp.size() == 0) { getline(cin, tmp); }
        overs = atoi(tmp.c_str());
        T1.oversLimit = overs * 6;
        T2.oversLimit = overs * 6;

        // INNINGS 1: read events as single line and split
        cout << "\nEnter events for Innings 1 :" << endl;
        string eventsLine1;
        getline(cin, eventsLine1);
        if (eventsLine1.size() == 0) { getline(cin, eventsLine1); }
        vector<string> in1 = tokenizeLine(eventsLine1);

        size_t s=0, ns=1, nb=2;
        for (size_t i=0; i<in1.size(); i++) {
            if (T1.totalWickets >= 10) break;
            if (T1.completedBalls >= T1.oversLimit) break;
            processEvent(T1, T2, in1[i], s, ns, nb);
        }

        displayScore(T1);

        // INNINGS 2
        cout << "\nEnter events for Innings 2 :" << endl;
        string eventsLine2;
        getline(cin, eventsLine2);
        if (eventsLine2.size() == 0) getline(cin, eventsLine2);
        vector<string> in2 = tokenizeLine(eventsLine2);

        s=0; ns=1; nb=2;
        for (size_t i=0; i<in2.size(); i++) {
            if (T2.totalWickets >= 10) break;
            if (T2.completedBalls >= T2.oversLimit) break;
            processEvent(T2, T1, in2[i], s, ns, nb);
        }

        displayScore(T2);

        cout << "===== RESULT =====" << endl;
        if (T1.totalRuns > T2.totalRuns)
            cout << T1.name << " wins by " << (T1.totalRuns - T2.totalRuns) << " runs!" << endl;
        else if (T2.totalRuns > T1.totalRuns)
            cout << T2.name << " wins by " << (10 - T2.totalWickets) << " wickets!" << endl;
        else
            cout << "Match Tied!" << endl;
    }

    return 0;
}

