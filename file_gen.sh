#!/bin/bash
for letter in {a..z}; do
    cp template/head.cpp probs/$letter.cpp
done
