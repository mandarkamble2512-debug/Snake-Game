# A Snake-Game

**Finished**

Swift Snake is a pratice peoject made by Mandar D kamble

1) To compile and play
    - In SRC folder make a folder named build
    - Navigate your terminal in the folder build
    - Type `cmake ..` in your terminal
    - The result should be 
        > -- The C compiler identification is GNU 16.2.1

        > -- The CXX compiler identification is GNU 16.2.1

        > -- Detecting C compiler ABI info

        > -- Detecting C compiler ABI info - done

        > -- Check for working C compiler: /usr/bin/cc - skipped

        > -- Detecting C compile features

        > -- Detecting C compile features - done

        > -- Detecting CXX compiler ABI info

        > -- Detecting CXX compiler ABI info - done

        > -- Check for working CXX compiler: /usr/bin/c++ - skipped

        > -- Detecting CXX compile features

        > -- Detecting CXX compile features - done

        > -- Found SFML 2.6.2 in /usr/lib64/cmake/SFML

        > -- Configuring done (1.4s)

        > -- Generating done (0.0s)
        
        > -- Build files have been written to: ~/Snake Game/SRC/build
    - If it is not like this please re-check wether you system has (Editor note: the last line is modified) 
        - (atleast) SFML 2.5
        - (atleast) Cmake 3.5
    - If the output is exacly like expected then
        - Type `cmake --build .`
        - The Results should be
        >[ 50%] Building CXX object CMakeFiles/Swift-Snake.dir/main.cpp.o

        >[100%] Linking CXX executable Swift-Snake

        >[100%] Built target Swift-Snak
    - Then copy the Assets Folder to the build folder
    - Lastly type `./Swift-Snake` so the game could run

