#! /usr/bin/python3

# generate the chess board

from PIL import Image, ImageDraw

# Settings
grass_size = 128
card_size = 160

grass_width = 9
grass_height = 5
card_width = 8
card_height = 1

map_width = grass_width * grass_size
map_height = card_height * card_size + grass_height*grass_size

# Colors
map_bg = "#666666"
grass_light = "#00CC22"
grass_medium = "#00B222"
grass_dark = "#009010"
card_bg = "#965000"
text_color = "#000000"

# Create image and drawing context
img = Image.new("RGB", (map_width, map_height), map_bg)
draw = ImageDraw.Draw(img)

# Draw card
for row in range(card_height):
    for col in range(card_width):
        x1 = col * grass_size
        y1 = row * card_size
        x2 = x1 + grass_size
        y2 = y1 + card_size
        draw.rectangle([x1, y1, x2, y2], fill=card_bg)
        draw.line([x1, y1+grass_size, x2, y1+grass_size], fill="#000000")
        draw.line([x2-1, y1, x2-1, y2], fill="#000000")

# Draw grass
for row in range(grass_height):
    for col in range(grass_width):
        if (row+col) % 2 == 0:
            color = grass_light if row % 2 == 0 else grass_dark
        else:
            color = grass_medium
        x1 = col * grass_size
        y1 = row * grass_size + card_height * card_size
        x2 = x1 + grass_size
        y2 = y1 + grass_size
        draw.rectangle([x1, y1, x2, y2], fill=color)

# Save or show
img.save("map.png")
