//
// Created by Thomas Pegler on 14/03/2022.
//

#include <napi.h>
#include "include/Steganography.h"
#include <spdlog/spdlog.h>


Napi::Object init(Napi::Env env, Napi::Object exports) {
  spdlog::set_pattern("%Y-%m-%d %H:%M:%S,%e %l (%s:%#) %v");
  exports.Set(Napi::String::New(env, "encode"), Napi::Function::New(env, encode));
  exports.Set(Napi::String::New(env, "decode"), Napi::Function::New(env, decode));
  exports.Set(Napi::String::New(env, "match"), Napi::Function:: New(env, match));
  exports.Set(Napi::String::New(env, "getPHash"), Napi::Function:: New(env, getPHash));
  exports.Set(Napi::String::New(env, "findTextInImage"), Napi::Function::New(env, findTextInImage));
  return exports;
}

NODE_API_MODULE(steganography, init );
