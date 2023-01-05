# -*- coding: UTF-8 -*-
import subprocess
import os

def run_cmd(cmd):
    c = subprocess.Popen(cmd,stdout=subprocess.PIPE,stdin = subprocess.PIPE)
    out = c.stdout.readlines()
    list = []
    for line in out:
        list.append(str(line,encoding = "utf-8"))
    return list



var_list = run_cmd('git rev-list HEAD')


var_str = 'v1.0-slave-r' + str(len(var_list))+'-'+ var_list[0][0:9]

print(var_str)

file_path = os.path.abspath(os.path.dirname(__file__))
file_name = file_path + "\\version.h"

print("file path:",file_name)

file = open(file_name,'r',encoding="utf-8")

file_text = file.read().split('\n')

file.close()

for j in range(len(file_text)) :
    if "#define VERISION" in file_text[j]:
        file_text[j] = "#define VERISION    " + "\"" + var_str + "\""

file = open(file_name,'w',encoding="utf-8")

for j in range(len(file_text)) :
    file.write(file_text[j])
    if j!= len(file_text)-1:
        file.write("\n")

file.close()
