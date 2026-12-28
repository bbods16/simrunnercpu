// Inputs :
//   cfgPaths -> Config Paths
//   programWords -> Program Words in 32 bit blocks
//   outDir -> out directory
// Outputs :
//   runMetrics -> Run Metrics
//   reportFiles -> Report Files
//
// Interface Modes:
//   runOne -> runs only one CPU, outputs its Individual data
//   runCompare -> runs n cpu's and compares them where 1 < n <= 5
//
// File Description:
//   This will run an Orchestrator loop over instructions with the same program
//   reused for each CPU so Comparisons are fair
//
// Jobs:
//   1. Parse and validate each config and stop with errors if invalid
//   2. For each CPU, load the program and configure memory and pipeline
//   3. Repeat: Execute one instruction, get memory cost for any access, issue
//   it to the timer, until halted
//   4. Drain the pipeline and build metrics
//   5. After all runs diff each CPU against the first and write reports
//
// Requirements:
//   Multithreading for multiple CPU sims at the same time for speed
//   Timer for analyzing speed of the program
//
// Connection Calls:
//  Calls ConfigParser: parseConfig --> Gives Path to it, receives config
//  Calls InstructionCore: executeOne --> Gives Instructions to be executed,
//  Receives execution Info Calls MemorySystem: access --> Configures Cache size
//  and latency Calls PipelineTimer: issue --> sends each instruction for timing
//  Calls MetricsCollector: record --> Builds metric and diffs
//  Calls ReportWriter: writeRun --> writes output files
//
// Program Sequence:
// User ->* SimRunner ->* SimRunner -> ConfigParser -> InstructionCore ->
// PipelineTimer -> MetricsCollector -> ReportWriter
//
// Program states:
//  Idle -> Running: run requested
//  Running -> Reporting: all programs Halted
//  Reporting -> Idle: files written
//
#include <bits/stdc++.h>
using namespace std;

int main() { return 0; }
