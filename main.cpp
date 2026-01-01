#include "./metaprogramming.hpp"
#include "./tuple.hpp"
#include "./TestUtilities.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>


constexpr size_t muq_tuple = 1;
constexpr size_t std_tuple = 2;

namespace muq = muq_lib;

using muq::testing::Tester;
using muq::testing::TesterWithBuilder;



int main(){
    using namespace muq_lib;

    Tester::test("constructor",[](){
        auto c1 = make_copy_counter<muq_tuple>();
        auto c2 = make_copy_counter<std_tuple>();

        muq::Tuple t1{9,c1,1.99};
        std::tuple t2{9,c2,1.99};

        ASSERT(c1==c2);
    });


    Tester::test("make_tuple",[](){
        auto c1 = make_copy_counter<muq_tuple>();
        auto c2 = make_copy_counter<std_tuple>();

        make_tuple(8,c1,1.1);
        std::make_tuple(8,c2,1.1);

        ASSERT(c1==c2);
    });


    TesterWithBuilder<1>::test("get demo",[](auto&& builder){
        auto c1 = make_copy_counter<muq_tuple>();
        auto c2 = make_copy_counter<std_tuple>();

        auto&& tuple1 =builder.build(muq::Tuple{2,c1,4});
        auto&& tuple2 =builder.build(std::tuple{2,c1,4});

        auto v1 = get<1>(std::forward<decltype(tuple1)>(tuple1));
        auto v2 = get<1>(std::forward<decltype(tuple2)>(tuple2));

        auto v3 = get<0>(std::forward<decltype(tuple2)>(tuple2));
        auto v4 = get<0>(std::forward<decltype(tuple2)>(tuple2));
        ASSERT(v1==v2);
        ASSERT(v3==v4);

       // std::cerr<< "built: "<<type_id_with_cvr<decltype(t)>().pretty_name()<<'\n';
    });


    TesterWithBuilder<2>::test("tuple_cat with 2 args",[](auto&& builder){
        auto c1 = make_copy_counter<muq_tuple>();
        auto c2 = make_copy_counter<std_tuple>();

        auto&& [muq_t1,muq_t2] =builder.build(muq::Tuple{43,c1,true},muq::Tuple{false,c1,1.2});
        auto&& [std_t1,std_t2] =builder.build(std::tuple{43,c1,true},std::tuple{false,c1,1.2});


        auto muq_t12 = muq::tuple_cat(std::forward<decltype(muq_t1)>(muq_t1),std::forward<decltype(muq_t2)>(muq_t2));
        auto std_t12 = std::tuple_cat(std::forward<decltype(std_t1)>(std_t1),std::forward<decltype(std_t2)>(std_t2));


        testing::static_for<0, detail::tuple_size_v<decltype(muq_t12)>>([&](auto i){
            ASSERT(get<1>(muq_t12)==get<1>(std_t12));
        });

    });




    static_assert(detail::tuple_size_v<Tuple<int,bool>> == 2);
    static_assert(detail::tuple_size_v<Tuple<int,bool,double,float>> == 4);


}
