#pragma once


#include <type_traits>

template<typename...>
struct type_list{};

template<typename LIST>
struct empty : std::false_type{};

template<template<typename...> class LIST>
struct empty<LIST<>> : std::true_type{};


// functions
template<typename LIST>
struct front;

template<template<typename...> class LIST, typename T0,typename... Ts>
struct front<LIST<T0,Ts...>>
{
    using type = T0;
};

template<typename LIST>
using front_t = typename front<LIST>::type;

template<typename LIST>
struct back;


template<typename LIST>
struct back;

template<template<typename...> class LIST, typename T>
struct back<LIST<T>>
{
    using type = T;
};

template<template<typename...> class LIST,typename T, typename... Ts>
struct back<LIST<T, Ts...>>
{
    using type = typename back<LIST<Ts...>>::type;
};


template<std::size_t N,typename LIST>
struct at;

template<template<typename...> class LIST,typename T0,typename... Ts>
struct at<0,LIST<T0,Ts...>>
{
    using type = T0;
};


template<template<typename...> class LIST,std::size_t N,typename T0,typename... Ts>
struct at<N,LIST<T0,Ts...>>
{
  static_assert(N< sizeof...(Ts) +1,"index out of bounds");
  using type = typename at<N-1,LIST<Ts...>>::type;
};



template<typename LIST>
struct pop_front;

template<template<typename...> class LIST,typename T0,typename... Ts>
struct pop_front<LIST<T0,Ts...>>
{
    using type = LIST<Ts...>;
};

template<typename LIST>
using  pop_front_t  = typename pop_front<LIST>::type;

template<typename T,typename LIST>
struct push_front;

template<template<typename...> class LIST,typename T,typename... Ts>
struct push_front<T,LIST<Ts...>>
{
    using type = LIST<T,Ts...>;
};

template<typename LIST>
struct pop_back;

template<template<typename...> class LIST ,typename T>
struct pop_back<LIST<T>>{
    using type = LIST<>;
};

template<template<typename...> class LIST,typename T,typename... Ts>
struct pop_back<LIST<T,Ts...>>
{
    using type = typename push_front<T,typename pop_back<LIST<Ts...>>::type>::type;
};

// ANY matching

template<template<typename> class PREDICATE,typename LIST>
struct any;

// template<template<typename> class PREDICATE,template<typename...> class LIST>
// struct any<PREDICATE,LIST<>> : std::false_type{};

// template<template<typename> class PREDICATE,typename LIST>
// struct any : std::conditional_t<PREDICATE<typename front<LIST>::type>::value, std::true_type, any<PREDICATE,typename pop_front<LIST>::type>>{};
//
template<template<typename> class PREDICATE,template<typename... > class LIST,typename... Ts>
struct any<PREDICATE,LIST<Ts...>>  : std::bool_constant<(PREDICATE<Ts>::value || ...)>{};

template<template<typename> class PREDICATE, typename LIST>
inline constexpr bool any_v = any<PREDICATE, LIST>::value;


static_assert(any_v<std::is_integral, type_list<float, double, int>>);
static_assert(!any_v<std::is_integral, type_list<float, double>>);
// static_assert(!any_v<std::is_integral,type_list<std::string,double,float>>, "err");
//

template<typename SEARCH,typename LIST>
struct contains_type;

template<template<typename...> class LIST,typename SEARCH,typename... Ts>
struct contains_type<SEARCH,LIST<Ts...>> : std::bool_constant<(std::is_same_v<SEARCH,Ts> || ...)>{};

// good quant
// template<typename SEARCH, typename LIST>
// inline constexpr bool contains_type_v = contains_type<SEARCH,LIST>::value;

template<typename T>
struct same_as_pred
{
template<typename U>
    struct predicate : std::is_same<T,U> {};
};

template<typename SEARCH, typename LIST>
inline constexpr bool contains_type_v = any_v<same_as_pred<SEARCH>::template predicate,LIST>;

template<typename SEARCH,typename LIST>
using contains_type_t = contains_type<SEARCH, LIST>;

template<typename...>
struct LIST2{};
