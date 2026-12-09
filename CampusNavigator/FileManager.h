// FileManager.h - MODULE 3 (Fawad): saving and loading all data to a text file.
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Graph.h"
#include "EventManager.h"

// Writes locations, roads and events to a file. Returns true on success.
bool saveData(const string& filename, const Graph& graph, const EventManager& events);

// Reads the file into graph and events (old data is cleared first).
// 'skipped' = number of damaged lines that were ignored.
// Returns false if the file does not exist or is not a valid data file.
bool loadData(const string& filename, Graph& graph, EventManager& events, int& skipped);

#endif
