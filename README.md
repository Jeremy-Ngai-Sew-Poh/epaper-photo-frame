# ePaper Photo Frame

A nice, colourful ePaper display to display beautiful memories! 

![Hero image](images/hero_image.jpg)
![Back view](images/back_view.jpg)

Uses Seeed Studio XIAO ESP32 EE04 board and 7.3 inch Spectra 6 e-paper display. Pulls image remotely from your private GitHub repo, and push the image to the panel.

I always loved e-paper display especially the color ones, why not make a photo album?? 

Demo video: https://vimeo.com/1256115960

## Design

### Image Fetching
To remotely update the picture without hassle of reflashing bitmap, it fetches raw binary images from a private GitHub repository using Private Access Token (PAT). In a nutshell, here is the entire process:

1. The ESP32 wakes up from deep sleep, initialise the display, gets last image index from ROM and connects to WiFi.
2. Sends a HTTP GET request to PAT GitHub Contents API endpoint to fetch `playlisy.json` to get images path and sleep interval.
3. Once ESP32 parse the json file, it finds the next image order (idx + 1).
4. Request the chosen image path with GitHub PAT, then stream the .bin raw bytes into ESP32's PSRAM buffer.
5. Pushes the buffer to the epaper panel, and the new image index is saved. Enter deep sleep. 

## Setup
1. Create a private GitHub repo containing `playlist.json` and `images/` folder. 
2. Run the `convert.py` python script to convert your image into dithered `.bin` image file. 
3. Generate GitHub PAT with Read-only access limited to the repo. 
4. Add credential to `secrets.h`, and flash the code.

## Repository Structure
* `cad/`: Fusion project file, 3D print file, and acrylic board cutting file.
* `firmware/`: Arduino IDE sketch for ESP32.
* `images/`: Project images and journal entries
* `playlist_repo_example/`: Private repo structure and config file.
* `python/`: Python script to bulk dither image and export `.bin` images files.

## Bill of Material (BOM)
![bom](images/bom.jpg)

| Component | Variation | Quantity | Link | Price |
| :--- | :--- | :---: | :--- | ---: |
| 7.3" spectra™ 6 E-Ink ePaper Display | - | 1 | [Seeed Studio](https://www.seeedstudio.com/7-3inch-Six-Color-eInk-ePaper-Display-with-800x480-Pixels-p-6567.html?sensecap_affiliate=ubcJlOC&referring_service=link) | $45 |
| XIAO ePaper Display Board(ESP32-S3) - EE04 | EE04 | 1 | [Seeed Studio](https://www.seeedstudio.com/XIAO-ePaper-Display-Board-EE04-p-6560.html?sensecap_affiliate=ubcJlOC&referring_service=link) | $10 |
| 606090 LiPo Battery | - | 1 | [Aliexpress](https://s.click.aliexpress.com/e/_c35iJfhT) | $8 |
| Custom cut acrylic board | 2mm thick | 1 | - | $3 |
| M2.5 Screws | 6mm length | 6 | [Aliexpress](https://s.click.aliexpress.com/e/_c34BkHBx) | $1 |
| M3 Screws | 8mm length | 4 | [Aliexpress](https://s.click.aliexpress.com/e/_c34BkHBx) | $1 |
| | | | | $68 |

## CAD Design
![cad front](images/cad_front.png)
![cad back](images/cad_back.png)
Designed in Autodesk Fusion.

## License
This project is licensed under the GNU General Public License v3.0. See the LICENSE file for details.
