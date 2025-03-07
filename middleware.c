// This an attempt to create correct struct and interfaces for middleware implementation

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Handler Handler;
typedef struct Request Request;
typedef struct Response Response;
typedef struct Middleware Middleware;

typedef int (*WrapRequest)(Middleware *, Request **);
typedef int (*WrapResponse)(Middleware *, Response **);
typedef int (*HandlerFunc)(Handler *, Request *, Response **);

int run_handler(
    Handler *h,
    Request *request,
    Response **response);

struct Handler
{
    HandlerFunc func;
    void *param;
};
struct Middleware
{
    Handler h;
    WrapRequest wrap_request;
    WrapResponse wrap_response;
    Handler *next;
};

typedef struct Request
{
} Request;

typedef struct Response
{
} Response;

int run_middleware(Middleware *self, Request *request, Response **response)
{
    self->wrap_request(self, &request);
    int err = run_handler(self->next, request, response);
    if (err != 0)
    {
        return err;
    }
    self->wrap_response(self, response);
    return 0;
}

int run_handler(
    Handler *h,
    Request *request,
    Response **response)
{
    return h->func(h, request, response);
    return 0;
}

int apply_middlerware(
    Handler **handler,
    WrapRequest wrap_request,
    WrapResponse wrap_response,
    void *param)
{
    Middleware *m = malloc(sizeof(*m));
    *m = (Middleware){
        .h = {.func = (HandlerFunc)run_middleware, .param = param},
        .next = *handler,
        .wrap_request = wrap_request,
        .wrap_response = wrap_response,
    };
    *handler = (Handler *)m;
    return 0;
}

int print_param_request(Middleware *m, Request **request)
{
    printf("Running request wrapper of %s\n", (const char *)m->h.param);
    return 0;
}

int print_param_response(Middleware *m, Response **response)
{
    printf("Running response wrapper of %s\n", (const char *)m->h.param);
    return 0;
}

int hello(Handler *h, Request *request, Response **reponse)
{
    printf("Hello, %s!\n", (const char *)h->param);
    return 0;
}

int main(void)
{
    Handler handler = {.func = hello, .param = "World"};
    run_handler(&handler, NULL, NULL);

    Handler *wrapped = &handler;

    apply_middlerware(&wrapped, print_param_request, print_param_response, "Middleware 1");
    run_handler(wrapped, NULL, NULL);

    apply_middlerware(&wrapped, print_param_request, print_param_response, "Middleware 2");
    run_handler(wrapped, NULL, NULL);
    return 0;
}




// struct Request
// {
//     verb
//         url
//             headers body
// }

// struct QueryRequest
// {
//     Request params
// }

// struct PostRequest
// {
//     QueryRequest parsed_body
// }

// Query *
// middleware_query_get(Request *req);

// hash_table *middleware_data;
// Handler *middleware_query_string(Handler *h){
//     h2 = h // copy

//              h2 -> middlerwares += parse_query

//     return h2}

// handler_doc = middleware_doc(file_hander)
//     handler_api = middleware_query_string(api_hanler)

//     = > handler_home / doc = > handler_doc / api = > handler_api

//                                                    Handler *middleware(Handler *child)
// {
//     return func
// }

// typedef struct
// {

// } Handler;

// Response *handler_exec(Handler *h, Request *req)
// {
//     for (func in h->middleware)
//     {
//     }
// }

// Response *func(Request *req, Handler *child)
// {
//     /// nia nia nia Request
//     Response *resp = child(req)
//         /// nia nia nia Response
//         return resp
// }
