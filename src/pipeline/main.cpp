//******** Copyright � 2026 Jishnu Periya, Jonathon Bell. All rights reserved.
//*
//*
//*  Version : $Header:$
//*
//*
//*  Purpose : Implementation for class `harmony::pitch`.
//*
//*
//****************************************************************************

#include <fstream>                  //for std::ifstream
#include <iostream>                 //for std::cout      
#include <thread>

#include "pipe.h"

using namespace kineflow::pipeline;

void multiply(pipe<int>& source_to_multiply, pipe<int>& multiply_to_sink, int factor)
{
  auto num = source_to_multiply.take_when_available();
  multiply_to_sink.put(num * factor);
}

void source(pipe<int>& source_to_muliply, int length)
{
  for (int i = 1; i < length; i++)
  {
    source_to_muliply.put(i);
  }
}

void sink(pipe<int>& multiply_to_sink)
{
  std::cout <<multiply_to_sink.take_when_available()<<std::endl;
}

int main()
{
  pipe<int> source_to_mul;
  pipe<int> mul_to_sink;
  std::jthread multiply_runner(multiply, std::ref(source_to_mul), std::ref(mul_to_sink), 2);
  std::jthread source_runner(source, std::ref(source_to_mul),10);
  std::thread sink_runner(sink, std::ref(mul_to_sink));
  return 0;
}

  //todo: learn later

  // if(std::ifstream file_stream("/mnt/c/git-repo/kineflow/examples/calculator_pipeline.json");file_stream.is_open())
  //another way- helper fun
  // try
  // {
  //   {/* code */}
  // }
  // catch(const std::exception& e)
  // {
  //   std::cerr << e.what() << '\n';
  // }
  //
  // std::ifstream file_stream("C:/Users/jishn/CLionProjects/kineflow/examples/calculator_pipeline.json");
  //
  // if (!file_stream.is_open())
  // {
  //   std::cerr << "Failed to open pipeline JSON file" << std::endl;
  //   return 1;
  // }
  // nlohmann::json tree;
  // try
  // {
  //   tree = parse_pipeline_json(file_stream);
  // }
  // catch (const std::exception& e)
  // {
  //   std::cerr << "Pipeline parse failed: " << e.what() << std::endl;
  //   return 1;
  // }
  //
  // if (!tree.contains("filters") || !tree["filters"].is_array())
  // {
  //   std::cerr << "Pipeline must contain an array field named filters" << std::endl;
  //   return 1;
  // }
  //
  // std::vector<std::unique_ptr<filter>> filters;
  // std::unordered_map<int, filter*> filters_by_id; //todo:new
  // filters.reserve(tree["filters"].size());
  //
  // for (const auto& filter_json : tree["filters"])
  // {
  //   filters.push_back(create_filter(filter_json));
  //   filters_by_id[filter_json["id"].get<int>()] = filters.back().get(); //todo:new
  // }
  //
  //
  //
  // for (const auto& f : filters)
  // {
  //   f->process(0.0, 0.1);
  // }
  //

//   return 0;
// }