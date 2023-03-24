[1/2] Building CXX object CMakeFiles/agario.dir/src/quadLeafs.cpp.o
FAILED: CMakeFiles/agario.dir/src/quadLeafs.cpp.o 
/usr/bin/c++   -std=gnu++17 -MD -MT CMakeFiles/agario.dir/src/quadLeafs.cpp.o -MF CMakeFiles/agario.dir/src/quadLeafs.cpp.o.d -o CMakeFiles/agario.dir/src/quadLeafs.cpp.o -c /home/merlin/Projets/Projects/cpp/Agario/src/quadLeafs.cpp
In file included from /usr/include/c++/12.2.1/vector:62,
                 from /home/merlin/Projets/Projects/cpp/Agario/src/FreeList.h:3,
                 from /home/merlin/Projets/Projects/cpp/Agario/src/quadLeafs.cpp:2:
/usr/include/c++/12.2.1/bits/stl_construct.h: In instantiation of ‘void std::_Destroy(_ForwardIterator, _ForwardIterator) [with _ForwardIterator = Leaf*]’:
/usr/include/c++/12.2.1/bits/alloc_traits.h:850:15:   required from ‘void std::_Destroy(_ForwardIterator, _ForwardIterator, allocator<_T2>&) [with _ForwardIterator = Leaf*; _Tp = Leaf]’
/usr/include/c++/12.2.1/bits/stl_vector.h:730:15:   required from ‘std::vector<_Tp, _Alloc>::~vector() [with _Tp = Leaf; _Alloc = std::allocator<Leaf>]’
/home/merlin/Projets/Projects/cpp/Agario/src/quadLeafs.cpp:74:74:   required from here
/usr/include/c++/12.2.1/bits/stl_construct.h:188:51: error: static assertion failed: value type is destructible
  188 |       static_assert(is_destructible<_Value_type>::value,
      |                                                   ^~~~~
/usr/include/c++/12.2.1/bits/stl_construct.h:188:51: note: ‘std::integral_constant<bool, false>::value’ evaluates to false
ninja: build stopped: subcommand failed.
