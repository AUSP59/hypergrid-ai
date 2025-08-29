// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <cstdlib>
#include <stdexcept>
#include <string>
#ifndef HYPERGRID_NO_EXCEPTIONS
  #define HG_THROW(msg) throw std::runtime_error(std::string("HyperGrid: ")+ (msg))
#else
  #define HG_THROW(msg) std::abort()
#endif
#ifndef NDEBUG
  #define HG_ASSERT(cond, msg) do { if(!(cond)) HG_THROW(msg); } while(0)
#else
  #define HG_ASSERT(cond, msg) do { (void)sizeof(cond); } while(0)
#endif
#define HG_EXPECT(cond, msg) HG_ASSERT(cond, msg)
