// Config Parser
// Use: Utilized to read a cpu description file and turns it into a validated
// CPU configuration record
//
// Invariant: This must not simulate instructions, run programs, or write any
// output files
//
//
// Input:
//    cfgPath -> the path which represents the current location of the config
//    file
//
// Outputs:
//    cpuConfig -> The configuration file [config.CpuConfig]
//    ParseErrors -> The list of all the parsing errors resulted from reading
//    the file contents
//        ** Multiple Errors can occur per file, they are only reported after
//        EOF to see all the info and report all of it at the same time **
//
// Interfaces:
//  parseConfig -> string path -> CpuConfig
//  validateConfig -> CpuConfig -> string list of the errors
//      ** If returns empty then config is correct and can run, ELSE the config
//      needs to be fixed until all errors are removed **
//
// Program mechanics:
//    Line-Based key=value parser with defaults, because config files are small
//    and flat
//    1. Read the file one line at a time and skip blank lines and comments
//    2. Split each line at the first equals sign into a key and a value
//    3. Store known keys in the config record and note unknown keys as errors
//    4. Fill any missing keys with MIPS-like defaults
//    5. Check values are in range, such as pipeline depth of 1 to 8 and cache
//    sizes being powers of two
//
// Connectors:
//    Called by Simrunner -> parseConfig
//    Sends to Pipeline Timer -> cpuConfig
//
// Module Sequence:
//    Caller -> configParser -> configParser ->* ConfigParser ->* ConfigParser
//    ->* ConfigParser ->* ConfigParser ->* Caller

#include <cstdint>
#include <map>
#include <string>

#pragma once

using namespace std;

/**
 * @brief overhead data contained by the Config including name and Frequency
 *
 *
 *
 */
struct Metadata {
  string configName; // Just the configuration, doesnt affect program
  double Clockfreq;  // Clock frequency in GHz
};

struct PipelineArch {
  // The internals of the pipeline system required to run each phase
  uint32_t stages;    // The number of stages a program has
  bool hasForwarding; // Determines if the program uses forwarding in the
                      // pipeline or not
  bool hasHazardDetection;
  ; // Determines if hazard detection is on in the pipeline
};

enum class BranchPolicy {
  StallUntilResolved,
  PredictNotTaken,
  PredictTaken,
  BranchDelaySlot
};
struct ExecLatencies {

  // Latencies for all the operations in Cycles

  uint32_t alu_latency;   // add, sub, and, or, slt
  uint32_t load_latency;  // lw, lb, lh (MEM stage duration)
  uint32_t store_latency; // sw, sb, sh
  uint32_t mult_latency;  // mult, multu (HI/LO operations)
  uint32_t div_latency;   // div, divu
};
struct CacheMem {
  bool simulate_cache; // Turns On the cache simulation to be added into the
                       // machine
  uint32_t l1_hit_cycles;
  uint32_t l1_miss_penalty;
};

struct CpuConfig {
  Metadata metaData;
  PipelineArch pipelineArch;
  BranchPolicy branchpolicy;
  uint32_t branch_resolve_stage; // Stage [n] {1 < n <= PipelineArch.stages }
  uint32_t branch_mispredict_penalty; // Penalty is recognized in [n] stages
  ExecLatencies executionLatencies;
};

// ===========================================================================================================
// Functions: All the functions contained by the Module ConfigParser
// ===========================================================================================================
// FileRead() -> Reads the file line by line
// paramSet() -> Sets the config param to said value or to a MIPS default value
//
//
//
//
