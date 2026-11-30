#define test data faormat
#read in data
##start timer
#wait time
#check list that hasnt recahed time yet
#if has write into telem file
#if not wait

import os
import time

print ("starting telem sim ...")
folder = "testConfig"
files = os.listdir(folder)
print("pick a test to run from list below")
count = 1
for i in files:
    print (count,": " + i)
    count+=1

file_select = int(input(""))

fileName = folder+"/"+files[file_select-1]

print(fileName)
lines=[]
with open(fileName) as fileHandler:
    for x in fileHandler:
        lines.append(x)
fileHandler.close()

timer=0

try:
    while len(lines) != 0:
        id,value,timeStamp = lines[0].split(",")
        if int(timeStamp) <= timer:
            telem = open ("data/telem.csv", "a")
            telem.write(lines[0])
            telem.close()
            print ("time is now: " + lines[0])
            lines.pop(0)
        else:
            time.sleep(0.2)
            timer+=0.2
except:
    print ("invalid file chosen")


telem = open ("data/telem.csv", "w")
telem.close()
print ("run finsihed")

#read data in and store each line in a queue
#start timer
#check first item in list against timer
#if tie hanst met yet ignore
#if has
# output into file
#stay in loop