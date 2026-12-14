#!/bin/bash

echo "Nhap n"
read n
i=1
while [ "$i" -lt "$n" ]
do
  echo "$i"
  i=$((i+1))
done

