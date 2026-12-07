---
title: "ePaper Photo Frame"
author: "Jeremy-Ngai-Sew-Poh"
description: "A nice, colourful ePaper to display beautiful memories!"
created_at: "2026-11-24"
---

# November 24: Designed epaper backplate in Fusion

I got the 3d model for the epaper panel and the pcb, so i worked on the backplate for the epaper panel and designed some screw mounts for the pcb board. Had to scratch my head for the clearance because you know epaper are super fragile.

![journal](images/journal/journal1.1.png)
![journal](images/journal/journal1.2.png)

**Total time spent: 1 hours**

# November 25: Worked on backplate and case in Fusion

Today i added the battery bracket onto the backplate, added screw lock and clip for the backplate so it can be secured on the case, added type c connector and button cutout on the case, and optitmised the overall case thickness from ~20mm to 17mm. Took me a while to design the backplate mount for the case because i literally have no where to put screws, so i can only make a clip. Anyways its sent for 3d printing!  

![journal](images/journal/journal2.1.png)
![journal](images/journal/journal2.2.png)
![journal](images/journal/journal2.3.png)

**Total time spent: 3 hours**

# November 26: Designed back cover for custom acrylic sheet

I wanted to make the back cover transparent so it looks nice, but if i 3d print it, it will cost a lot and the transparency might not be what i wanted.. so i decided to use acrylic board they cost the halve of a 3d printed one and has great transparency! I designed it in autocad and It’s a pure nightmare bro It’s my first time using and it literally took me 1 hour to design just a few shapes.. later i realised i could also do the same in fusion 360 in just 5 minute. but anyways great experience.

![journal](images/journal/journal3.1.png)

**Total time spent: 1 hours**

# November 27: Added battery ADC to check battery voltage

I worked on the code to use esp32's adc feature to get analog read on the battery pin and then calculated its voltage and battery level. the first time i tested no matter what the battery voltage says 0 even though the enable mosfet pin is high, i forgot to add a delay() after enabling the pin lol.

![journal](images/journal/journal4.1.png)

**Total time spent: 1 hours**

# November 28: Added bitmap array fetching from github using personal access token

I wrote the code for the esp32 to connect to wifi to download .bin file from my private github repo using pat so i can update photo remotely without using sd card or reflashing. Just discovered that we can use pat so that my photos stays private.

![journal](images/journal/journal5.1.png)

**Total time spent: 1 hours**

# November 29: Added json fetching and parsing for playlist.json 

I worked on the code to fetch the playlist.json file from my repo to get the image path and sleep time interval. then using the image path, it downloads the image .bin file from github and display it onto the epaper. it keep tracks of the image index using preferences.h.

![journal](images/journal/journal6.1.png)
![journal](images/journal/journal6.2.png)

**Total time spent: 1 hours**

# November 30: Added WiFi connection failure error fallback

I worked on making an error screen with text and a bitmap image for WiFi tiimeout error. Had some issue with the fonts compatibility because with this library, the built in font is very limited, so i had to manually convert .ttf font file into .h bitmap font file to import it. Im gonna make the error screen for other kind of error as well. 

![journal](images/journal/journal7.1.png)
![journal](images/journal/journal7.2.png)

**Total time spent: 1 hours**

# December 1: Added more error fallback and added auto center text function

I worked on a bunch of error fallback that could happen when fetching the json file and images, well since i wanted to make the text centered, i had to make a simple function to use the display width to minus the text width and divide by 2 to find the center x. Since every fonts has different size, i had to also add the font support. Next, im gonna optimise my code!

![journal](images/journal/journal8.1.png)

**Total time spent: 1 hours**

# December 3: Improvised code logic and fixed logic fallback so it runs smoothly

I worked on fixing and improving code logic so the final product can work smoothly, for some functions theres actually some logic error i made which might lead to error sometimes when things don't go expected like when the wifi disconnected when it is fetching the image which it can be stuck on downloading it. So today no cool feature, just imrpovising!

![journal](images/journal/journal9.1.png)

**Total time spent: 1 hours**

# December 6: Finalised case and backplate for 3d printing

JLC3DP told me that since my case and backplate are wide and flat, it is very prone to wrapping and deforming after printing.. I don't think it is fixable because how many supports and ribs i add, it will also be the same thing. so i decided to heat the part in hot water and flatten the prints once it arrives. i actually have done this before, it works surprizingly well. so i finalised the 3d file to make it easier for me to flatten it once it arrives.

![journal](images/journal/journal10.1.png)
![journal](images/journal/journal10.2.png)

**Total time spent: 1 hours**

# December 7: Write README.md 

While i wait for the enclosure, i wrote the README.md about the project.

![journal](images/journal/journal11.1.png)

**Total time spent: 1 hours**