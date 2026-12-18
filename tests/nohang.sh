#!/bin/bash
for i in $(seq 200); do dig @127.0.0.2 -p 5353 example.com +short & done;
wait