# -*- coding: UTF-8 -*-
import os,time
from pathlib import Path

result = os.popen('git rev-list HEAD')

var_list = [i for i in result]


version_num = [int(x) for x in f'{len(var_list):03d}']

# main ver
version_num[0] = 1

# x.x.x
version_str = f'{version_num[0]}.{version_num[1]}.{version_num[2]}'
# x.x.x-xxxxxxxxx
var_str_full = f'v{version_str}-{var_list[0][0:9]}'

print(var_str_full)

path = os.fspath(Path(__file__).resolve().parent)

with open(path + "\\version.h", 'r', encoding="utf-8") as f:
    file_text = f.read().split('\n')


start_idx, stop_idx = 0, 0


def search_use_range():
    for i, text in enumerate(file_text):
        if 'auto version ctrl start' in text:
            start_idx = i
        elif 'auto version ctrl end' in text:
            stop_idx = i
    return start_idx, stop_idx


start_idx, stop_idx = search_use_range()

del file_text[start_idx+1:stop_idx]

start_idx, stop_idx = search_use_range()

for _ in range(2):
    file_text.insert(start_idx+1, "")


def insert_info(idx, text):
    file_text.insert(idx+2, text)


insert_info(start_idx, f'#define VERISION           "{var_str_full}" ')
insert_info(start_idx, f'#define SHORT_VERSION      "{version_str}" ')
insert_info(start_idx, f'#define MAJOR_VER          {version_num[0]} ')
insert_info(start_idx, f'#define MINOR_VER          {version_num[1]} ')
insert_info(start_idx, f'#define PATCH_VER          {version_num[2]} ')
insert_info(start_idx, f'#define MONTH              {time.strftime("%m")} ')
 
    
with open(path + "\\version.h", 'w', encoding="utf-8") as f:
    for i,t in enumerate(file_text) :
        if i < len(file_text)-1:
            f.write(t + "\n")
        else:
            f.write(t)