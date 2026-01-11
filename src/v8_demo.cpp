#include <iostream>
#include <string>
#include <vector>


#include <v8.h>
#include <libplatform/libplatform.h>

using namespace v8;

int main(int argc, char* argv[]) {
  // Initialize V8 platform via Node's API (Node initializes V8 internally,
  // but libnode-dev exposes headers to allow embedding Node/V8 features).

  // Create a V8 isolate and a handle scope
  V8::InitializeICUDefaultLocation(argv[0]);
  V8::InitializeExternalStartupData(argv[0]);
  std::unique_ptr<v8::Platform> platform = v8::platform::NewDefaultPlatform();
  V8::InitializePlatform(platform.get());
  V8::Initialize();

  Isolate::CreateParams create_params;
  create_params.array_buffer_allocator = ArrayBuffer::Allocator::NewDefaultAllocator();
  Isolate* isolate = Isolate::New(create_params);

  {
    Isolate::Scope isolate_scope(isolate);
    HandleScope handle_scope(isolate);

    Local<Context> context = Context::New(isolate);
    Context::Scope context_scope(context);

    // Simple JS to run
    std::string js = "const x = 40 + 2; x;";

    Local<String> source = String::NewFromUtf8(isolate, js.c_str(), NewStringType::kNormal).ToLocalChecked();
    Local<Script> script;
    if (!Script::Compile(context, source).ToLocal(&script)) {
      std::cerr << "Failed to compile script" << std::endl;
      return 1;
    }

    Local<Value> result;
    if (!script->Run(context).ToLocal(&result)) {
      std::cerr << "Failed to run script" << std::endl;
      return 1;
    }

    String::Utf8Value utf8(isolate, result);
    std::cout << "Script result: " << (*utf8 ? *utf8 : "<string conversion failed>") << std::endl;
  }

  isolate->Dispose();
  V8::Dispose();
  V8::ShutdownPlatform();
  delete create_params.array_buffer_allocator;

  return 0;
}
