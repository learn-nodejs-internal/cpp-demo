#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <uv.h>
#include <v8.h>
#include <libplatform/libplatform.h>

using namespace v8;

// C++ 端的输出逻辑，会被映射到 JS 的 output()
void OutputCallback(const FunctionCallbackInfo<Value>& args) {
    Isolate* isolate = args.GetIsolate();
    if (args.Length() < 1) return;
    
    // 将 JS 字符串转为 C++ 字符串并打印
    String::Utf8Value str(isolate, args[0]);
    printf("V8 Output: %s\n", *str);
}

// 模拟执行一段 JS 代码
void RunJsTask(Isolate* isolate, const char* src) {
    HandleScope handle_scope(isolate);
    Local<Context> context = isolate->GetCurrentContext();

    Local<String> source = String::NewFromUtf8(isolate, src).ToLocalChecked();
    Local<Script> script = Script::Compile(context, source).ToLocalChecked();
    script->Run(context).ToLocalChecked();
}

// Libuv 定时器回调
void OnTimer(uv_timer_t* handle) {
    const char* js_code = (const char*)uv_handle_get_data((uv_handle_t*)handle);
    Isolate* isolate = Isolate::GetCurrent();

    if (js_code && isolate) {
        RunJsTask(isolate, js_code);
    } else {
        fprintf(stderr, "Error: Invalid data or isolate in OnTimer\n");
    }
}

int main(int argc, char* argv[]) {
    // 1. 初始化 V8
    V8::InitializeICUDefaultLocation(argv[0]);
    V8::InitializeExternalStartupData(argv[0]);
    std::unique_ptr<Platform> platform = platform::NewDefaultPlatform();
    V8::InitializePlatform(platform.get());
    V8::Initialize();

    Isolate::CreateParams create_params;
    create_params.array_buffer_allocator = ArrayBuffer::Allocator::NewDefaultAllocator();
    Isolate* isolate = Isolate::New(create_params);

    {
        Isolate::Scope isolate_scope(isolate);
        HandleScope handle_scope(isolate);

        // 2. 创建全局模板并绑定 output 方法
        Local<ObjectTemplate> global = ObjectTemplate::New(isolate);
        global->Set(isolate, "output", FunctionTemplate::New(isolate, OutputCallback));

        Local<Context> context = Context::New(isolate, NULL, global);
        Context::Scope context_scope(context);

        // 3. 设置 Libuv 事件循环
        uv_loop_t* loop = uv_default_loop();

        // 任务 1: 输出 hi
        uv_timer_t timer_hi;
        uv_timer_init(loop, &timer_hi);
        uv_handle_set_data((uv_handle_t*)&timer_hi, (void*)"output('hi');");
        uv_timer_start(&timer_hi, OnTimer, 0, 1000);

        // 任务 2: 输出 hello
        uv_timer_t timer_hello;
        uv_timer_init(loop, &timer_hello);
        uv_handle_set_data((uv_handle_t*)&timer_hello, (void*)"output('hello');");
        uv_timer_start(&timer_hello, OnTimer, 500, 1000);

        printf("V8 + Libuv Engine started...\n");
        uv_run(loop, UV_RUN_DEFAULT);
    }

    // 清理
    isolate->Dispose();
    V8::Dispose();
    V8::ShutdownPlatform();
    delete create_params.array_buffer_allocator;
    return 0;
}