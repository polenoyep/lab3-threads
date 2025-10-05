#!/bin/bash

echo "=== Лабораторная работа 3 - Тестирование ==="
echo ""

echo "1. Сборка программ..."
make all
echo ""

echo "2. Тестирование гонки данных..."
echo "Без синхронизации:"
./thread_race 4 1000000 unsync

echo -e "\nC мьютекстом:"
./thread_race 4 1000000 mutex

echo -e "\nC атомиками:"
./thread_race 4 1000000 atomic

echo -e "\n3. Тестирование Produser-Consumer..."
./prodcons -P 2 -C 2 -N 100000 -B 64

echo -e "\n=== Тестирование завершено ==="
