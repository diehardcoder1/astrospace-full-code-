#include<bits/stdc++.h>
using namespace std;
const int INF = 1e9; // Globally define a large value for infinity
/* Custom structure to bundle
a single one-way flight route's details together*/
struct Route {
int from;
int to;
int fuel;
};
/* u = station id(source)
v = station id(destination)
weight = fuel cost
dist[] = distance array
parent[] = parent array */
bool relax(int u, int v, int weight, int dist[], int parent[]) {
if (dist[u] != INF && dist[u] + weight < dist[v]) {
dist[v] = dist[u] + weight;
parent[v] = u;
return true;
}
return false;
}
//level 1 (Bellman-Ford)

int level1(){
ifstream file("sample_world.txt");
if (!file) {
cout << "Error: Could not open sample_world.txt\n";
return -1;
}
string line, word;
int startFuel = 0, numPlaces = 0, numRoutes = 0;
string placeNames[105];
Route routes[1005];

// Read the file line by line
while (getline(file, line)) {
if (line.empty() ||line.substr(0, 2) == "//") {
continue;
}
if (line == "[FLIGHT]") {
break;
}
}
if (!file) {
cout << "Error: FLIGHT section not found!\n";
return -1;
}
/*Read FUEL, PLACES, and
ROUTES data from the [FLIGHT] section*/
file>>word>>startFuel;
file>>word>>numPlaces;
for (int i = 0; i < numPlaces; i++) {
// Read the station name in a temporary variable
string name;
int id;
// temporary variable to hold station number
file>>id>>name;
placeNames[id] = name;
}
file>>word>>numRoutes;
for (int i = 0; i < numRoutes; i++) {
file >> routes[i].from >> routes[i].to >> routes[i].fuel;
}
file.close();

//Core: Bellman-Ford algorithm
int min_fuel[105], parent[105];
int src = 0;
// Assuming the source station is the first one (index 0)
for(int v = 0; v < numPlaces; v++) {
min_fuel[v] = INF;
parent[v] = -1;
//there is no parent for the vertex v initially
}
min_fuel[src] = 0; // Distance from source to itself is 0
for(int pass = 1;pass<=numPlaces;pass++){
for(int i=0;i<numRoutes;i++){
bool updated = relax(routes[i].from,routes[i].to,routes[i].fuel,min_fuel,parent);
if(updated && pass == numPlaces){
cout<<"BROKEN MAP\n";
return -1;
}
}
}
//condition check for destination unreachable or fuel is not enough
int destination = numPlaces - 1;
/* numPlaces -1 gives the exact ID number
of the final desination*/
if (min_fuel[destination] == INF || min_fuel[destination] > startFuel) {
cout << "GAME OVER\n";
return -1;
}
/*Reconstruct the winning route by walking backward
through parent[] breadcrumbs*/
int routeStops[105];
// Empty list to store the station numbers
int totalStops = 0;
// Counter starting at 0 items

int currentStation = destination;
// Start standing at the last station (Station_Omega)

while (currentStation != -1) {
// Keep walking backward until we pass Earth_Base (-1)
routeStops[totalStops] = currentStation;
// Save the station we are standing on
totalStops++;
currentStation = parent[currentStation];
// Jump backward to the previous station
}
// Print the route in forward order (from the end of path[] down to index 0)
cout << "Best route: ";
for (int i = totalStops - 1; i >= 0; i--) {
cout << placeNames[routeStops[i]]; // Look up and print the station's text name
if (i > 0) cout << " -> "; // Print an arrow between stations (skip after the last one)
}
cout << "\n";
/* Calculate fuel statistics and
return remaining fuel as Level 1's score*/
int fuelUsed = min_fuel[destination];
// Total fuel spent on the cheapest route
int fuelLeft = startFuel - fuelUsed;
// Remaining fuel in Astro's tank
int points = fuelLeft;
// Level 1 awards 1 point for each unit of remaining fuel
cout << "Fuel used = " << fuelUsed << ", ";
cout << "Fuel left = " << fuelLeft << ", ";
cout << "Points = " << points << endl;
return points;
}

//level 2 (LCS)
// Calculates LCS and also reconstructs the matching letters.
int calculateLCS(string secret, string player, string &matched) {

int n = secret.length();
int m = player.length();

int dp[101][101] = {};

// Build the dynamic programming table.
for (int i = 1; i <= n; i++) {
for (int j = 1; j <= m; j++) {

if (secret[i - 1] == player[j - 1]) {

dp[i][j] = dp[i - 1][j - 1] + 1;

} else {

dp[i][j] = max(dp[i - 1][j],
dp[i][j - 1]);
}
}
}

// Reconstruct the matching subsequence.
int i = n;
int j = m;

matched = "";

while (i > 0 && j > 0) {

if (secret[i - 1] == player[j - 1]) {

matched += secret[i - 1];

i--;
j--;

} else if (dp[i - 1][j] >= dp[i][j - 1]) {

i--;

} else {

j--;
}
}

// Reverse because reconstruction happens backwards.
reverse(matched.begin(), matched.end());

return dp[n][m];
}

int level2() {

ifstream file("sample_world.txt");

if (!file) {

cout << "Error: Could not open sample_world.txt\n";
return -1;
}

string line;
string secret = "";
bool inDoor = false;

// Find the DOOR section and read its secret code.
while (getline(file, line)) {

if (line.find("[DOOR]") != string::npos) {

inDoor = true;
continue;
}

if (inDoor) {

stringstream ss(line);
string key;

if (!(ss >> key))
continue;

if (key == "CODE") {

ss >> secret;
break;
}

// Stop if another section starts.
if (line.find('[') != string::npos)
break;
}
}

file.close();

if (secret.empty()) {

cout << "Error: Door code not found!\n";
return -1;
}

// Convert secret code to uppercase.
for (char &ch : secret) {
ch = toupper(static_cast<unsigned char>(ch));
}

int required = (secret.length() + 1) / 2;

int points = 0;
bool doorOpened = false;

cout << "LEVEL 2\n";
cout << "MISSION: OPEN THE DOOR\n";

cout << "The secret code contains "
<< secret.length() << " letters.\n";

cout << "You need at least "
<< required << " matching letters.\n";

cout << "You have 3 attempts.\n\n";


// Give the player three attempts.
for (int attempt = 1; attempt <= 3; attempt++) {

string player;
string matched;

cout << "Attempt " << attempt << "/3\n";
cout << "Enter your code: ";

cin >> player;
cin.ignore(10000, '\n'); // Throw away anything typed after a space

// dp table in calculateLCS() is only 101 x 101, so cap the guess.
if (player.length() > 100) {
player = player.substr(0, 100);
}

// Convert player's code to uppercase.
for (char &ch : player) {
ch = toupper(static_cast<unsigned char>(ch));
}

// Calculate the LCS score.
int score = calculateLCS(secret, player, matched);

cout << "Matching letters: " << score << "\n";

cout << "Matched subsequence: ";

if (matched.empty())
cout << "None";
else
cout << matched;

cout << "\n";

// Check whether the door opens.
if (score >= required) {

doorOpened = true;

points = 10 * score;

cout << "\n*** DOOR OPENED! ***\n";

cout << "Congratulations, Astro!\n";

cout << "Points earned = "
<< points << "\n";

break;

} else {

cout << "Door stays shut!\n";

// Extra feature: Door hint.
int needed = required - score;

cout << "Hint: You need "
<< needed
<< " more matching letters.\n";

if (attempt < 3) {
cout << "Try again!\n\n";
}
}
}

// If all attempts fail.
if (!doorOpened) {

cout << "\nMISSION FAILED!\n";
cout << "The door remains locked.\n";
cout << "Points earned = 0\n";

points = -1; // -1 tells the caller the mission failed
}

cout << "=============================\n";

return points;
}

//level 3 (BFS)

// Direction arrays for Up, Down, Left and Right.
int rowMove[4] = {-1, 1, 0, 0};
int colMove[4] = {0, 0, -1, 1};


int level3() {

ifstream file("sample_world.txt");

if (!file) {
cout << "Error: Could not open sample_world.txt\n";
return -1;
}

string line;
int rows = 0, cols = 0, oxygen = 0;
string word;

// Find the MAZE section.
while (getline(file, line)) {

if (line == "[MAZE]") {
break;
}
}

if (!file) {
cout << "Error: MAZE section not found!\n";
return -1;
}

// Read maze information.
file >> word >> rows;
file >> word >> cols;
file >> word >> oxygen;

// Validate maze dimensions.
if (rows <= 0 || rows > 50 ||
cols <= 0 || cols > 50) {

cout << "Error: Invalid maze dimensions!\n";
return -1;
}

// Store the maze.
vector<string> maze(rows);

for (int i = 0; i < rows; i++) {

file >> maze[i];

if ((int)maze[i].length() != cols) {
cout << "Error: Invalid maze row!\n";
return -1;
}
}

file.close();

// Find starting position A and destination C.
int startRow = -1, startCol = -1;
int endRow = -1, endCol = -1;

for (int i = 0; i < rows; i++) {

for (int j = 0; j < cols; j++) {

if (maze[i][j] == 'A') {
startRow = i;
startCol = j;
}

if (maze[i][j] == 'C') {
endRow = i;
endCol = j;
}
}
}

if (startRow == -1 || endRow == -1) {

cout << "Error: Starting point or crew not found!\n";
return -1;
}


// BFS DATA STRUCTURES

// Stores minimum distance from A to each cell.
vector<vector<int>> distance(
rows, vector<int>(cols, -1)
);

// Stores the previous row and column.
vector<vector<int>> parentRow(
rows, vector<int>(cols, -1)
);

vector<vector<int>> parentCol(
rows, vector<int>(cols, -1)
);

// Queue stores the coordinates of cells.
queue<pair<int, int>> q;


// Start BFS from A.
q.push({startRow, startCol});

distance[startRow][startCol] = 0;


cout << "LEVEL 3"<<endl;
cout << "MISSION: FIND THE CREW\n";

cout << "Starting BFS exploration...\n";


// BREADTH-FIRST SEARCH

while (!q.empty()) {

// Get the front cell from the queue.
int currentRow = q.front().first;
int currentCol = q.front().second;

q.pop();


// Stop when the crew is reached.
if (currentRow == endRow &&
currentCol == endCol) {

break;
}


// Explore all four directions.
for (int d = 0; d < 4; d++) {

int newRow = currentRow + rowMove[d];
int newCol = currentCol + colMove[d];


// Check whether the new position is inside the maze.
if (newRow >= 0 && newRow < rows &&
newCol >= 0 && newCol < cols) {


// Check whether the cell is not a wall
// and has not been visited before.
if (maze[newRow][newCol] != '#' &&
distance[newRow][newCol] == -1) {


// Calculate distance.
distance[newRow][newCol] =
distance[currentRow][currentCol] + 1;


// Store the parent coordinates.
parentRow[newRow][newCol] = currentRow;
parentCol[newRow][newCol] = currentCol;


// Add the new cell to the queue.
q.push({newRow, newCol});
}
}
}
}


// CHECK WHETHER THE CREW CAN BE REACHED.

if (distance[endRow][endCol] == -1) {

cout << "No path found to the crew!\n";
cout << "GAME OVER\n";
cout << "Points earned = 0\n";

return -1;
}


// Calculate shortest distance and remaining oxygen.
int steps = distance[endRow][endCol];

int oxygenLeft = oxygen - steps;


cout << "Fewest steps = " << steps << "\n";
cout << "Oxygen available = " << oxygen << "\n";
cout << "Oxygen left = " << oxygenLeft << "\n";


// CHECK OXYGEN AVAILABILITY.

if (oxygenLeft < 0) {

cout << "\nNot enough oxygen to reach the crew!\n";
cout << "GAME OVER\n";
cout << "Points earned = 0\n";

return -1;
}


// RECONSTRUCT THE SHORTEST PATH.

int currentRow = endRow;
int currentCol = endCol;

// Mark the shortest path with *.
while (!(currentRow == startRow &&
currentCol == startCol)) {

if (maze[currentRow][currentCol] == '.') {
maze[currentRow][currentCol] = '*';
}

int previousRow = parentRow[currentRow][currentCol];
int previousCol = parentCol[currentRow][currentCol];

currentRow = previousRow;
currentCol = previousCol;
}


// DISPLAY THE MAZE WITH THE SHORTEST PATH.

cout << "\nShortest path (*):\n";

for (int i = 0; i < rows; i++) {

for (int j = 0; j < cols; j++) {

cout << maze[i][j];
}

cout << "\n";
}


// CALCULATE POINTS.

int points = oxygenLeft;

cout << "\n*** CREW RESCUED! ***\n";

cout << "Astro successfully reached the crew!\n";

cout << "Points earned = " << points << "\n";

cout << "============================\n";

return points;
}


//level 4 0/1 Knapsack

int getMax(int firstVal, int secondVal) {
if (firstVal > secondVal) {
return firstVal;
} else {
return secondVal;
}
}
int knapsack01(int capacity,string itemName[],int Weight[],int Value[],int itemCount ){
int DPTable[105][105];
for (int currentCap = 0; currentCap <= capacity; currentCap++) {
DPTable[0][currentCap] = 0;
}
for (int item = 1; item <= itemCount; item++) {
DPTable [item][0] = 0;
}
for (int item = 1; item <= itemCount; item++) {
for (int currentCap = 1; currentCap <= capacity; currentCap++) {
// Check if the current item fits inside currentCap (using 0-indexed weights/values)
if (Weight[item - 1] <= currentCap) {
int takeItem = Value[item - 1] + DPTable[item - 1][currentCap - Weight[item - 1]];
int skipItem = DPTable[item - 1][currentCap];
DPTable[item][currentCap] = getMax(takeItem, skipItem);
} else {
// Too heavy to fit, so copy the value from above
DPTable[item][currentCap] = DPTable[item - 1][currentCap];
}
}
}
// Backtrack to find which items were chosen
string chosenNames[105]; // Stores the names of packed items
int chosenCount = 0; // Counts how many items were packed
int totalWeight = 0; // Tracks total weight used
int remainingCap = capacity;
for (int item = itemCount; item > 0 && remainingCap > 0; item--) {
if (DPTable[item][remainingCap] != DPTable[item - 1][remainingCap]) {
chosenNames[chosenCount] = itemName[item - 1];
chosenCount++;
totalWeight = totalWeight + Weight[item - 1];
remainingCap = remainingCap - Weight[item - 1];
}
}
// Print the max items that Astro selected to pack in his spaceship
cout << "Packed cargo: ";
if (chosenCount == 0) {
cout << "None";
}
else {
/* Loop backward so the selected items print in the same order
as the map file*/
for (int i = chosenCount - 1; i >= 0; i--) {
cout << chosenNames[i];
if (i > 0) cout << ", ";
}
}
cout << "\n";
cout << "Total weight = " << totalWeight << "/" << capacity << endl;
return DPTable[itemCount][capacity];
// Return the max value that can be packed
}
int level4(){
ifstream file("sample_world.txt");
if (!file) {
cout << "Error: Could not open sample_world.txt"<< endl;
return -1;
}
string line,word;
// Holds one full line of text while scanning for [CARGO]
// Temporary bucket to catch label words like "CAPACITY" and "ITEMS"
int capacity = 0, itemCount = 0;
// Stores the maximum weight the spaceship can carry (15)
// Stores how many items are available to choose from (5)
string itemNames[105];
// Array storing each item's text name (e.g., "Moon_Dust")
int weights[105];
// Array storing each item's weight
int values[105];
// Array storing each item's point value

while (getline(file, line)) {
if (line.empty() || line.substr(0, 2) == "//") {
continue;
}
// Stop scanning as soon as our finger lands on the exact [CARGO] section header.
if (line == "[CARGO]") {
break;
}
}
file >> word >> capacity; // Read the spaceship's cargo capacity
file >> word >> itemCount;
// Read how many items are available to choose from

// Loop 'itemCount' times to read each item's 3 pieces of data into our arrays
for (int i = 0; i < itemCount; i++) {
file >> itemNames[i] >> weights[i] >> values[i];
}
file.close();

cout << "LEVEL 4"<< endl;
cout << "MISSION: PACK THE CARGO"<< endl;

// Run the 0/1 Knapsack algorithm to find the best items and capture the total score
int points = knapsack01(capacity, itemNames, weights, values, itemCount);

cout << "Points earned = " << points << endl;
return points;

}

// level 5 (Huffman Coding)

char huffChar[200];
// Stores the character at each tree node (leaves hold letters/spaces)
int huffFreq[200];
// Stores the frequency (count) of each node
int leftChild[200];
// Index of the left child in the tree
int rightChild[200];
// Index of the right child in the tree
int totalNodes = 0;
// Counts total nodes created in the Huffman tree

int huffQueue[100];
// Simple array acting as our Min-Priority Queue (holds node indices)
int qSize = 0;
// Current number of active nodes waiting inside huffQueue/Queue Size

//Inserts a node index 'nodeIdx' into the priority queue
void insertQueue(int nodeIdx) {
huffQueue[qSize] = nodeIdx;
// Place the new node at the end of the queue
qSize++;
}

/* Finds, removes, and returns the node index
with the smallest frequency*/
int extractMin() {
int minPos = 0;
// Assume the first item in huffQueue has the smallest frequency

// Scan the rest of huffQueue to find the true smallest frequency
for (int i = 1; i < qSize; i++) {
if (huffFreq[huffQueue[i]] < huffFreq[huffQueue[minPos]]) {
minPos = i; // if found a smaller frequency, update minPos
}
}

int minNode = huffQueue[minPos];
// Save the winning node index to return
huffQueue[minPos] = huffQueue[qSize - 1];
// Fill the gap by moving the last item into minPos
qSize--;
// Shrink the queue size by 1
return minNode;
}

/* Core function to build the Huffman Tree */
int buildHuffmanTree(char uniqueChars[], int charFreqs[], int uniqueCount) {
// 1. Create a leaf node for every unique character and push it into huffQueue
for (int i = 0; i < uniqueCount; i++) {
huffChar[totalNodes] = uniqueChars[i];
// Store character (e.g., 'E', ' ')
huffFreq[totalNodes] = charFreqs[i];
// Store how many times it appeared
leftChild[totalNodes] = -1;
// Leaf nodes have no left child
rightChild[totalNodes] = -1;
// Leaf nodes have no right child
insertQueue(totalNodes);
// Add this leaf node to the priority queue
totalNodes++;
// Move to next free slot in node arrays
}

// Edge case safety: if the message only had 1 unique character
if (uniqueCount == 1) {
return extractMin();
}

// 2. Merge the two smallest nodes (uniqueCount - 1) times to build the tree
for (int i = 1; i <= uniqueCount - 1; i++) {
int parentNode = totalNodes++;
// Allocate a brand-new internal parent node

int x = extractMin();
// Pull out the smallest-frequency node
leftChild[parentNode] = x;
// Attach it as the left child (represents bit '0')

int y = extractMin();
// Pull out the second-smallest frequency node
rightChild[parentNode] = y;
// Attach it as the right child (represents bit '1')

// Parent's frequency is the sum of its two children's frequencies
huffFreq[parentNode] = huffFreq[x] + huffFreq[y];

insertQueue(parentNode);
// Put the new combined parent node back into the queue
}


return extractMin();
}


/* PURPOSE: Walks down Astro's Huffman compression tree from the root
to each character leaf, printing every letter's binary signal
code and saving its compressed bit length.*/

/*
currentNode: The index of the current node in the Huffman tree arrays.
signalBits: An array that temporarily holds the sequence of 0s and 1s
representing the path taken from the root to the current
node.
bitDepth: The current depth in the tree, which also indicates how many
bits have been recorded in signalBits.
charBitLengths: An array that will store the final bit length for
each character once its leaf node is reached.
*/

void buildSignalCodes(int currentNode, int signalBits[], int bitDepth, int charBitLengths[]) {
// Go left in the Huffman tree: record a '0' signal bit and move one level deeper
if (leftChild[currentNode] != -1) {
signalBits[bitDepth] = 0;
buildSignalCodes(leftChild[currentNode], signalBits, bitDepth + 1, charBitLengths);
}

// Go right in the Huffman tree: record a '1' signal bit and move one level deeper
if (rightChild[currentNode] != -1) {
signalBits[bitDepth] = 1;
buildSignalCodes(rightChild[currentNode], signalBits, bitDepth + 1, charBitLengths);
}

/*Base case: reached a leaf node (both children are -1),
meaning we found a character */
if (leftChild[currentNode] == -1 && rightChild[currentNode] == -1) {
int finalBitLen = bitDepth;
// Normally, the code length equals how many steps down we climbed

/*If the message only had 1 unique letter, bitDepth is 0,
so give it a 1-bit code ('0')*/
if (bitDepth == 0) {
finalBitLen = 1;
signalBits[0] = 0;
}

// Print the character (display "[SPACE]" clearly if it is a space ' ')
if (huffChar[currentNode] == ' ') {
cout << " '[SPACE]' : ";
} else {
cout << " '" << huffChar[currentNode] << "' : ";
// this spacing aligns the output for better readability
}

/*Print the collected 0s and 1s that form this character's
compressed signal*/
for (int i = 0; i < finalBitLen; i++) {
cout << signalBits[i];
}
cout << " (freq = " << huffFreq[currentNode] << ")"<< endl;

/*Save the bit length for this character to calculate total compressed
transmission bits*/
unsigned char letter = huffChar[currentNode];
charBitLengths[letter] = finalBitLen;
}
}

//ASCII character frequency counter
int countCharacterFrequencies(string message, char uniqueChars[], int charFreqs[]) {
int asciiCount[256] = {0};
// Frequency table for all standard ASCII characters (initialized to 0)

//Loop through every character in the message and increment its count
for (int i = 0; i < (int)message.length(); i++) {
unsigned char ch = message[i]; // Grab the current character (e.g., 'C', 'R', or ' ')
asciiCount[ch]++; // Add 1 to that character's slot in the ASCII table
}

//Collect only the characters that appeared at least once into parallel arrays
int uniqueCount = 0;
// Tracks how many distinct characters exist in the message
for (int asciiCode = 0; asciiCode < 256; asciiCode++) {
if (asciiCount[asciiCode] > 0) {
uniqueChars[uniqueCount] = (char)asciiCode;
// Save the character
charFreqs[uniqueCount] = asciiCount[asciiCode];
// Save its frequency count
uniqueCount++;
// Move to the next slot
}
}

return uniqueCount;
}


int level5() {
ifstream file("sample_world.txt");
if (!file) {
cout << "Error: Could not open sample_world.txt\n";
return -1;
}

string line;
string message = "";


while (getline(file, line)) {
if (line.empty() || line.substr(0, 2) == "//") {
continue;
}
if (line == "[MESSAGE]") {
break;
}
}

// Read the next non-empty line containing "TEXT CREW IS SAFE COMING HOME"
while (getline(file, line)) {
if (line.empty() || line.substr(0, 2) == "//") {
continue;
}
// Check if the line starts with "TEXT " (first 5 characters)
if (line.size() > 5 && line.substr(0, 5) == "TEXT ") {
// substr(5) grabs everything after "TEXT ", preserving all spaces inside the message
message = line.substr(5);
break;
}
}
file.close();

if (message.empty()) {
cout << "Error: No transmission message found!"<< endl;
return -1;
}

// Reset global tree/queue counters so replaying Level 5 starts fresh
totalNodes = 0;
qSize = 0;

//Count how many times each ASCII character appears in the message
int asciiCount[256] = {0};
for (int i = 0; i < (int)message.length(); i++) {
unsigned char ch = message[i];
asciiCount[ch]++;
}

// Pack only the characters that actually appeared into parallel arrays
char uniqueChars[200];
// Stores the unique characters that appeared in the message
int charFreqs[200];
// Stores how many times each unique character appeared
int uniqueCount = 0;
// Count of unique characters found in the message

/* Loop through all possible ASCII characters (0-255)
to find characters that actually appear in the message */
for (int c = 0; c < 256; c++) {
if (asciiCount[c] > 0) {
uniqueChars[uniqueCount] = (char)c;
charFreqs[uniqueCount] = asciiCount[c];
uniqueCount++;
}
}

// Display Level 5 mission banner and original text
cout << "MISSION: COMPRESS TRANSMISSION"<< endl;
cout << "Message: \"" << message << "\"\n" << endl;

//Build the Huffman Tree and get the root node index
int root = buildHuffmanTree(uniqueChars, charFreqs, uniqueCount);

// Walk the tree to print Huffman codes and store bit lengths
int codeBits[100];
int codeLengths[256] = {0};
cout << "Huffman Code Table:"<<endl;
buildSignalCodes(root, codeBits, 0, codeLengths);

// Step 4: Calculate original bits (8 bits per char) vs. Huffman compressed bits
int originalBits = message.length() * 8;
int compressedBits = 0;

for (int i = 0; i < uniqueCount; i++) {
unsigned char ch = uniqueChars[i];
compressedBits += charFreqs[i] * codeLengths[ch];
}

// Award 1 point for every bit saved by compression
int points = originalBits - compressedBits;
if (points < 0) points = 0;

cout << "\nOriginal size = " << originalBits << " bits"<<endl;
cout << "Compressed size = " << compressedBits << " bits"<<endl;
cout << "Bits saved (Points) = " << points << "bits"<<endl;

return points;
}


// ============================================================
// LEVEL 6: KRUSKAL'S MINIMUM SPANNING TREE (MST)
// Greedy Algorithm + Disjoint Set Union (DSU)
// Sort all links by cost, then choose the cheapest link that
// connects two different components (so no cycle is created).
// ============================================================

struct NetworkEdge {
    string fromName, toName;
    int u, v, cost;
};

struct DSU {
    vector<int> parent, rankValue;

    DSU(int n) {
        parent.resize(n);
        rankValue.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // FIND: returns the representative/root of a component.
    // Path compression makes future searches faster.
    int findSet(int x) {
        if (parent[x] != x)
            parent[x] = findSet(parent[x]);
        return parent[x];
    }

    // UNION: joins two different components using rank.
    void unite(int a, int b) {
        a = findSet(a);
        b = findSet(b);
        if (a == b) return;

        if (rankValue[a] < rankValue[b]) swap(a, b);
        parent[b] = a;
        if (rankValue[a] == rankValue[b])
            rankValue[a]++;
    }
};

int level6() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line, word;
    int budget = 0, stationCount = 0, linkCount = 0;
    vector<string> stations;
    vector<NetworkEdge> edges;

    // Locate the [NETWORK] section in sample_world.txt.
    while (getline(file, line)) {
        if (line == "[NETWORK]") break;
    }
    if (!file) {
        cout << "Error: [NETWORK] section not found!\n";
        return -1;
    }

    // Expected format:
    // BUDGET 60
    // STATIONS 6
    // Alpha Beta Gamma Delta Echo Zeta
    // LINKS 10
    // Alpha Beta 7
    file >> word >> budget;
    file >> word >> stationCount;

    if (stationCount <= 0 || stationCount > 100) {
        cout << "Error: Invalid station count!\n";
        return -1;
    }

    stations.resize(stationCount);
    for (int i = 0; i < stationCount; i++)
        file >> stations[i];

    file >> word >> linkCount;
    if (linkCount < 0 || linkCount > 1000) {
        cout << "Error: Invalid link count!\n";
        return -1;
    }

    // Convert station names into integer IDs for DSU.
    map<string, int> stationId;
    for (int i = 0; i < stationCount; i++)
        stationId[stations[i]] = i;

    for (int i = 0; i < linkCount; i++) {
        string a, b;
        int cost;
        file >> a >> b >> cost;

        if (!file) {
            cout << "Error: Invalid network link data!\n";
            return -1;
        }
        if (!stationId.count(a) || !stationId.count(b)) {
            cout << "Error: Unknown station name in network!\n";
            return -1;
        }

        NetworkEdge e;
        e.fromName = a;
        e.toName = b;
        e.u = stationId[a];
        e.v = stationId[b];
        e.cost = cost;
        edges.push_back(e);
    }
    file.close();

    cout << "\nLEVEL 6 - KRUSKAL'S MINIMUM SPANNING TREE\n";
    cout << "MISSION: CONNECT ALL SPACE STATIONS\n";
    cout << "Algorithm: Greedy + DSU (Disjoint Set Union)\n";

    // KRUSKAL STEP 1: sort links by ascending connection cost.
    sort(edges.begin(), edges.end(),
         [](const NetworkEdge &a, const NetworkEdge &b) {
             return a.cost < b.cost;
         });

    DSU dsu(stationCount);
    int totalCost = 0;
    int selectedEdges = 0;

    cout << "\nSelected links in the Minimum Spanning Tree:\n";

    // KRUSKAL STEP 2: choose an edge only if it joins two
    // different DSU components. This prevents cycles.
    for (int i = 0; i < (int)edges.size(); i++) {
        int rootU = dsu.findSet(edges[i].u);
        int rootV = dsu.findSet(edges[i].v);

        if (rootU != rootV) {
            dsu.unite(rootU, rootV);
            cout << edges[i].fromName << " -- "
                 << edges[i].toName << " : "
                 << edges[i].cost << "\n";

            totalCost += edges[i].cost;
            selectedEdges++;

            // An MST for V stations contains exactly V-1 edges.
            if (selectedEdges == stationCount - 1)
                break;
        }
    }

    if (selectedEdges != stationCount - 1) {
        cout << "Network is disconnected. Cannot connect all stations.\n";
        return -1;
    }

    cout << "\nMinimum connection cost = " << totalCost << "\n";
    cout << "Available budget = " << budget << "\n";

    if (totalCost > budget) {
        cout << "Not enough budget. Mission failed!\n";
        return -1;
    }

    int points = budget - totalCost;
    cout << "Remaining budget = " << points << "\n";
    cout << "Level 6 points = " << points << "\n";
    return points;
}


// ============================================================
// LEVEL 7: STABLE MERGE SORT - HALL OF FAME
// Divide and Conquer Algorithm.
// Sort players by score in descending order.
// Stability: if two scores are equal, their original order
// is preserved by taking the left-side player first (>=).
// ============================================================

struct Player {
    string name;
    int score;
};

// MERGE: combines two already-sorted halves into one sorted range.
void mergePlayers(vector<Player> &players,
                  vector<Player> &temp,
                  int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        // >= keeps the earlier player first when scores are equal.
        if (players[i].score >= players[j].score)
            temp[k++] = players[i++];
        else
            temp[k++] = players[j++];
    }

    while (i <= mid) temp[k++] = players[i++];
    while (j <= right) temp[k++] = players[j++];

    for (int x = left; x <= right; x++)
        players[x] = temp[x];
}

// MERGE SORT: divide the array, recursively sort both halves,
// then merge the sorted halves.
void mergeSortPlayers(vector<Player> &players,
                      vector<Player> &temp,
                      int left, int right) {
    if (left >= right) return; // Base case: one player is sorted.

    int mid = left + (right - left) / 2;

    // DIVIDE: sort left half and right half.
    mergeSortPlayers(players, temp, left, mid);
    mergeSortPlayers(players, temp, mid + 1, right);

    // CONQUER/COMBINE: merge both sorted halves.
    mergePlayers(players, temp, left, mid, right);
}

int level7(const string &pilotFromGame = "", int scoreFromGame = -1) {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line, word;
    int playerCount = 0;
    vector<Player> players;

    // Locate [HALL] in the sample data file.
    while (getline(file, line)) {
        if (line == "[HALL]") break;
    }
    if (!file) {
        cout << "Error: [HALL] section not found!\n";
        return -1;
    }

    file >> word >> playerCount;
    if (playerCount < 0 || playerCount > 1000) {
        cout << "Error: Invalid player count!\n";
        return -1;
    }

    // Read the existing Hall of Fame entries.
    for (int i = 0; i < playerCount; i++) {
        Player p;
        file >> p.name >> p.score;
        if (!file) {
            cout << "Error: Invalid Hall of Fame data!\n";
            return -1;
        }
        players.push_back(p);
    }
    file.close();

    cout << "\nLEVEL 7 - STABLE MERGE SORT\n";
    cout << "MISSION: UPDATE THE HALL OF FAME\n";
    cout << "Algorithm: Divide and Conquer (Stable Merge Sort)\n";

    // Add the current pilot's accumulated game score.
    // If you want to keep a permanent record, update [HALL]
    // in sample_world.txt after the game.
    string currentPilot = pilotFromGame;
    int currentScore = scoreFromGame;

    // In a full game, use the pilot name and score already collected.
    // When opened directly from the menu, ask for them manually.
    if (currentPilot.empty()) {
        cout << "\nEnter pilot name for leaderboard: ";
        cin >> currentPilot;
    }
    if (currentScore < 0) {
        cout << "Enter final score: ";
        cin >> currentScore;
    }

    Player newPlayer;
    newPlayer.name = currentPilot;
    newPlayer.score = currentScore;
    players.push_back(newPlayer);

    // Sort by descending score while preserving tie order.
    vector<Player> temp(players.size());
    mergeSortPlayers(players, temp, 0, (int)players.size() - 1);

    cout << "\n========== HALL OF FAME ==========\n";
    cout << left << setw(6) << "Rank"
         << setw(20) << "Pilot" << "Score\n";
    cout << "----------------------------------\n";

    for (int i = 0; i < (int)players.size(); i++) {
        cout << left << setw(6) << i + 1
             << setw(20) << players[i].name
             << players[i].score << "\n";
    }
    cout << "==================================\n";

    return 0; // Level 7 is a leaderboard stage, no extra points.
}


// ============================================================
// GAME FLOW / MAIN MENU
// Connects the teammates' Level 1-5 and your Level 6-7.
// ============================================================

void playFullGame() {
    string playerName;

    cout << "\n--- STARTING FULL GAME ---\n";
    cout << "Enter pilot name: ";
    cin >> playerName;

    int totalPoints = 0;
    int points;

    cout << "\nWelcome, Pilot " << playerName << "!\n";

    // The assignment's full-game flow runs Levels 1 through 6 first.
    for (int level = 1; level <= 6; level++) {
        cout << "\n\n******** STARTING LEVEL " << level
             << " ********\n";

        switch (level) {
            case 1: points = level1(); break; // Bellman-Ford
            case 2: points = level2(); break; // LCS
            case 3: points = level3(); break; // BFS
            case 4: points = level4(); break; // 0/1 Knapsack
            case 5: points = level5(); break; // Huffman Coding
            case 6: points = level6(); break; // Kruskal MST
            default: points = -1;
        }

        // Level 1 GAME OVER ends the full game, as required.
        if (level == 1 && points < 0) {
            cout << "\nMission stopped because Level 1 failed.\n";
            return;
        }

        // A failed later level awards no points, but the game can continue.
        if (points >= 0)
            totalPoints += points;

        cout << "\nCurrent game score = " << totalPoints << "\n";
        if (level < 6) {
            cout << "\nPress ENTER to continue to the next level...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }

    cout << "\n====================================\n";
    cout << "LEVELS 1-6 COMPLETE, " << playerName << "!\n";
    cout << "FINAL SCORE = " << totalPoints << "\n";
    cout << "====================================\n";

    // Level 7 receives the actual pilot name and accumulated score.
    cout << "\n******** STARTING LEVEL 7 ********\n";
    level7(playerName, totalPoints);
}

void playOneLevel() {
    int choice, points = 0;

    cout << "\nChoose a level (1-7): ";
    cin >> choice;

    switch (choice) {
        case 1: points = level1(); break;
        case 2: points = level2(); break;
        case 3: points = level3(); break;
        case 4: points = level4(); break;
        case 5: points = level5(); break;
        case 6: points = level6(); break;
        case 7: points = level7(); break;
        default:
            cout << "Invalid level. Choose between 1 and 7.\n";
            return;
    }

    if (points > 0)
        cout << "\nLevel " << choice << " completed. Points = "
             << points << "\n";
    else
        cout << "\nLevel " << choice << " did not award points.\n";
}

void showHallOfFame() {
    // Reuse Level 7's stable Merge Sort leaderboard.
    cout << "\nOpening Hall of Fame...\n";
    level7();
}

void showExtraFeatures() {
    cout << "\n========== EXTRA FEATURES ==========\n";
    cout << "1. Level 1 - Bellman-Ford: shortest fuel route\n";
    cout << "2. Level 2 - LCS: unlock the secret door\n";
    cout << "3. Level 3 - BFS: shortest path in maze\n";
    cout << "4. Level 4 - 0/1 Knapsack: optimize cargo\n";
    cout << "5. Level 5 - Huffman Coding: compress message\n";
    cout << "6. Level 6 - Kruskal MST: connect all stations\n";
    cout << "7. Level 7 - Stable Merge Sort: rank players\n";
    cout << "====================================\n";
}

void menu() {
    int button;

    while (true) {
        cout << "\n====================================\n";
        cout << "       ASTRO'S SPACE RESCUE\n";
        cout << "====================================\n";
        cout << "1. Play Full Game\n";
        cout << "2. Play One Level\n";
        cout << "3. Show Hall of Fame\n";
        cout << "4. Extra Features\n";
        cout << "0. Exit\n";
        cout << "------------------------------------\n";
        cout << "Press a button: ";

        if (!(cin >> button)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (button) {
            case 1: playFullGame(); break;
            case 2: playOneLevel(); break;
            case 3: showHallOfFame(); break;
            case 4: showExtraFeatures(); break;
            case 0:
                cout << "Bye bye, Pilot!\n";
                return;
            default:
                cout << "Oops! Pick a number from 0 to 4.\n";
        }
    }
}

int main() {
    menu();
    return 0;
}
