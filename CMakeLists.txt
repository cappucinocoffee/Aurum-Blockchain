cmake_minimum_required(VERSION 3.16)

project(AurumBlockchain
    VERSION 0.1.0
    DESCRIPTION "Aurum PoW Blockchain Core Skeleton"
    LANGUAGES CXX
)

# -------------------------------
# Global configuration
# -------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Warnings (reasonable, not aggressive)
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# -------------------------------
# Source files
# -------------------------------
set(CONSENSUS_SOURCES
    Consensus/block_types.cpp
    Consensus/consensus.cpp
    Consensus/difficulty.cpp
    Consensus/emission.cpp
)

set(MINING_SOURCES
    Mining/miner_node.cpp
)

set(NODE_SOURCES
    Node/mock_node.cpp
)

set(MAIN_SOURCES
    src/main.cpp
)

# -------------------------------
# Include directories
# -------------------------------
include_directories(
    .
    Consensus
    Mining
    Node
)

# -------------------------------
# Executable
# -------------------------------
add_executable(aurum_node
    ${CONSENSUS_SOURCES}
    ${MINING_SOURCES}
    ${NODE_SOURCES}
    ${MAIN_SOURCES}
)

# -------------------------------
# Platform notes
# -------------------------------
# Crypto/hash backend is still placeholder.
# Replace or link proper crypto library later if needed.
