#include <iostream>
#include <vector>
#include <queue>

using namespace std;

size_t verticesCount, edgesCount, guardsCount;
size_t runnerStart;

vector<vector<pair<long long, int>>> graph;

vector<long long> guardsTimes;
priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> guardsQueue;

vector<long long> runnerTimes;
priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> runnersQueue;

void countGuardsTime(void) {

    //Straznicy załatwieni w initialize :)

    while(!guardsQueue.empty()) {

        const long long currentValue = guardsQueue.top().first;
        const int currentVertex = guardsQueue.top().second;
        guardsQueue.pop();

        if(currentValue > guardsTimes[currentVertex]) {

            continue;
        }


        for(const auto &guardVertex : graph[currentVertex]) {

            const long long actualValue = guardVertex.first;
            const int actualVertex = guardVertex.second;

            if(guardsTimes[actualVertex] != -1 && guardsTimes[actualVertex] <= currentValue + actualValue) {

                continue;
            }

            guardsTimes[actualVertex] = currentValue + actualValue;
            guardsQueue.push({guardsTimes[actualVertex], actualVertex});
        }
    }
}

void countRunnerTime(void) {

    if(guardsTimes[runnerStart] == 0) {

        cout << -1;
        return;
    }

    while(!runnersQueue.empty()) {

        const long long currentValue = runnersQueue.top().first;
        const int currentVertex = runnersQueue.top().second;
        runnersQueue.pop();

        if(currentValue > runnerTimes[currentVertex]) {

            continue;
        }

        if(currentVertex == 1) {

            cout << runnerTimes[1]; 
            return;
        }

        for(const auto &runnerVertex : graph[currentVertex]) {

            const long long actualValue = runnerVertex.first;
            const int actualVertex = runnerVertex.second;

            if(runnerTimes[actualVertex] != -1 && runnerTimes[actualVertex] < actualValue + currentValue) {

                continue;
            }

            if(actualValue + currentValue >= guardsTimes[actualVertex] && guardsTimes[actualVertex] != -1) {

                continue;
            }
            
            runnerTimes[actualVertex] = actualValue + currentValue;

            runnersQueue.push({runnerTimes[actualVertex], actualVertex});
        }
    }

    cout << -1; 
}

void handleQuery(void) {

    countGuardsTime();
    countRunnerTime();
}

void initializeGraph(void) {

    cin >> verticesCount >> edgesCount >> guardsCount;

    guardsTimes.assign(verticesCount + 1, -1);
    runnerTimes.assign(verticesCount + 1, -1);
    graph.resize(verticesCount + 1);

    for(size_t edgeIdx = 0; edgeIdx < edgesCount; ++edgeIdx) {

        int a, b;
        long long value;
        cin >> a >> b >> value;

        graph[a].push_back({value, b});
        graph[b].push_back({value, a});
    }

    for(size_t guardIdx = 0; guardIdx < guardsCount; ++guardIdx) {

        size_t guard;
        cin >> guard;
        guardsQueue.push({0, guard});
        guardsTimes[guard] = 0;
    }

    cin >> runnerStart;
    runnerTimes[runnerStart] = 0;
    runnersQueue.push({0, runnerStart});
}

int main(void) {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    //
    initializeGraph();
    handleQuery();

    return EXIT_SUCCESS;
}