#include <cstddef>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <ios>
#include <random>
#include <string>
#include <vector>

#include <benchmark/benchmark.h>

namespace fs = std::filesystem;

struct Input {
    const std::string& content;
    const std::vector<std::string>& keys;
    const std::size_t iterations;
    std::mt19937& gen;
    std::uniform_int_distribution<>& dist;
};

typedef void (*WorkFunction)(benchmark::State& state, const Input& input);

struct Fixture {
    std::string  name;
    WorkFunction func;
};

#include <cjson/cJSON.h>
void read_cJSON(benchmark::State& state, const Input& input) {
    cJSON *root = nullptr;
    for (auto _ : state) {
        root = cJSON_ParseWithLength(input.content.data(), input.content.size());

        for (std::size_t i = 0; i < input.iterations; i++) {
            auto key = input.keys[input.dist(input.gen)];
            [[maybe_unused]] auto item = cJSON_GetObjectItemCaseSensitive(root, key.data());
        }

        cJSON_free(root);
    }
}

#include <nlohmann/json.hpp>
void read_nlohmann(benchmark::State& state, const Input& input) {
    nlohmann::json root;
    for (auto _ : state) {
        root = nlohmann::json::parse(input.content);

        for (std::size_t i = 0; i < input.iterations; i++) {
            auto key = input.keys[input.dist(input.gen)];
            [[maybe_unused]] auto item = root[key];
        }
    }
}

#include <rapidjson/document.h>
void read_rapidjson(benchmark::State& state, const Input& input) {
    rapidjson::Document root;
    for (auto _ : state) {
        root.Parse(input.content.data(), input.content.size());

        for (std::size_t i = 0; i < input.iterations; i++) {
            auto key = input.keys[input.dist(input.gen)];
            [[maybe_unused]] auto item = root.FindMember(key.data());
        }
    }
}

#include <simdjson.h>
void read_simdjson(benchmark::State& state, const Input& input) {
    simdjson::ondemand::parser   parser;
    simdjson::ondemand::document root;
    simdjson::padded_string      content(input.content);
    for (auto _ : state) {
        root = parser.iterate(content);

        for (std::size_t i = 0; i < input.iterations; i++) {
            auto key = input.keys[input.dist(input.gen)];
            [[maybe_unused]] auto item = root[key];
        }
    }
}

#include <yyjson.h>
void read_yyjson(benchmark::State& state, const Input& input) {
    yyjson_doc *doc;
    yyjson_val *root;
    for (auto _ : state) {
        doc  = yyjson_read(input.content.data(), input.content.size(), 0);
        root = doc->root;

        for (std::size_t i = 0; i < input.iterations; i++) {
            auto key = input.keys[input.dist(input.gen)];
            [[maybe_unused]] auto item = yyjson_obj_get(root, key.data());
        }

        yyjson_doc_free(doc);
    }
}

std::string slurp(const fs::path& filename) {
    constexpr std::size_t nread = 4096;

    std::ifstream stream(filename.generic_string());
    stream.exceptions(std::ios_base::badbit);

    if (not stream) throw std::ios_base::failure("file does not exist");

    std::string out, buf(nread, '\0');
    while (stream.read(&buf[0], nread)) out.append(buf, 0, stream.gcount());
    out.append(buf, 0, stream.gcount());

    return out;
}

std::size_t take_iterations_arg(int *argc, char **argv) {
    if (*argc < 2) return 1000;

    const char *arg = argv[1];
    (*argc)--;
    argv++;

    return std::stoll(arg);
}

const fs::path take_filename_arg(int *argc, char **argv) {
    if (*argc < 2) return "./data.json";

    const char *arg = argv[1];
    (*argc)--;
    argv++;

    return arg;
}

#define fixture(func) { #func, func }

static const Fixture fixtures[] = {
    fixture(read_cJSON),
    fixture(read_nlohmann),
    fixture(read_rapidjson),
    fixture(read_simdjson),
    fixture(read_yyjson),
};

#undef fixture

int main(int argc, char **argv) {
    char  arg0_default[] = "jsonbench";
    char *args_default[] = { arg0_default };
    if (!argv) {
        argc = 1;
        argv = args_default;
    }

    benchmark::Initialize(&argc, argv);
    const std::size_t iterations = take_iterations_arg(&argc, argv);
    const fs::path    filename   = take_filename_arg(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) return 1;

    // Slurp the input file and use RapidJSON to build a key-set for accesses
    const std::string        json = slurp(filename);
    std::vector<std::string> keys;

    {
        rapidjson::Document doc;
        doc.Parse(json.data(), json.size());

        for (auto member = doc.MemberBegin(); member < doc.MemberEnd(); member++) {
            keys.push_back(member->name.GetString());
        }
    }

    // Setup the random device
    std::mt19937 gen(std::time(nullptr));
    std::uniform_int_distribution<> dist(0, keys.size() - 1);

    // Register functions with argument input
    Input input = { json, keys, iterations, gen, dist };
    for (auto& fixture : fixtures) {
        benchmark::RegisterBenchmark(fixture.name, fixture.func, input);
    }

    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
    return 0;
}
