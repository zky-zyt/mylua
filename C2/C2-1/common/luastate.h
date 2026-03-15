//
#ifndef luastate_h
#define luastate_h 

#include "luaobject.h"

#define LUA_EXTRASPACE sizeof(void*) 
#define G(L) ((L)->l_G)

typedef TValue* StkId;

//虚拟机中执行函数的基础
struct CallInfo {
    StkId func;//指明函数位于stack中的位置
    StkId top;//指明被调用函数栈顶的位置
    int nresult;//被调用函数一共要返回多少个值
    int callstatus;//指明了函数调用的状态
    struct CallInfo* next;
    struct CallInfo* previous;
};

typedef struct lua_State {
    StkId stack;//栈，实际上是一个数组，暂存虚拟机运行过程中的临时变量
    StkId stack_last;//表示Lua虚拟机栈中开始不可以被使用的部分
    StkId top;//表示当前被调用的函数，在虚拟机栈顶位置
    int stack_size;//stack数组的大小
    struct lua_longjmp* errorjmp;
    int status;//状态
    struct lua_State* next;//下一个lua_State，通常在创建协程的时候会产生
    struct lua_State* previous;//上一个
    struct CallInfo base_ci;
    struct CallInfo* ci;//当前被调用函数的信息
    struct global_State* l_G;//全局状态
    ptrdiff_t errorfunc;//错误函数位于栈那个位置
    int ncalls;//进行多少次函数调用
} lua_State;

//global_State表示虚拟机的全局状态
typedef struct global_State {
    struct lua_State* mainthread;//线程，指向LX结构中的成员变量I
    lua_Alloc frealloc;//内存分配和回收函数
    void* ud;
    lua_CFunction panic;//当Lua虚拟机抛出异常，如果当前不处于保护模式，直接调用panic函数进行异常处理
} global_State;

struct lua_State* lua_newstate(lua_Alloc alloc, void* ud);//创建虚拟机实例
void lua_close(struct lua_State* L);//关闭虚拟机实例

void setivalue(StkId target, int integer);
void setfvalue(StkId target, lua_CFunction f);//将栈顶元素设置为c函数
void setfltvalue(StkId target, float number);//
void setbvalue(StkId target, bool b);
void setnilvalue(StkId target);//栈顶元素设置为nil
void setpvalue(StkId target, void* p);//栈顶元素设置为指针

void setobj(StkId target, StkId value);//将一个值复制到目标位置

void increase_top(struct lua_State* L);//增加栈顶指针
void lua_pushcfunction(struct lua_State* L, lua_CFunction f);
void lua_pushinteger(struct lua_State* L, int integer);
void lua_pushnumber(struct lua_State* L, float number);
void lua_pushboolean(struct lua_State* L, bool b);
void lua_pushnil(struct lua_State* L);
void lua_pushlightuserdata(struct lua_State* L, void* p);// 将轻量级用户数据压入栈

lua_Integer lua_tointegerx(struct lua_State* L, int idx, int* isnum);// 将栈中索引位置的值转换为整数
lua_Number lua_tonumberx(struct lua_State* L, int idx, int* isnum);//设置为浮点数
bool lua_toboolean(struct lua_State* L, int idx);
int lua_isnil(struct lua_State* L, int idx);

void lua_settop(struct lua_State* L, int idx);//设置栈顶位置
int lua_gettop(struct lua_State* L);//获取栈顶位置
void lua_pop(struct lua_State* L);//弹出一个元素

#endif 
