"""
Real-time Simulation Display Program

This Python program displays the simulation in real-time by reading the `evolution.json` file
whenever it changes. The program visualizes the data and updates dynamically based on the 
simulation's progress.

Parameters:
- The total number of turns in the simulation.
- The width (x) of the city grid.
- The height (y) of the city grid.
- The sleep duration set in the timer to optimize data refresh.

Author: Kalash Abdulaziz
Version: 1.0
Date: 2025
"""

import tkinter as tk
from tkinter import ttk
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import matplotlib.animation as animation
from PIL import Image, ImageTk
import random
import json
import os
from datetime import datetime
import sys

current_turn = -1
last_timestamp_modification = -1
data = None

x_data = []
y_data_healthy = []
y_data_sick = []
y_data_died = []
y_data_burnt = []

max_nb_turn = int(sys.argv[1])

line_healthy = None
line_sick = None
line_died = None
line_burnt = None

cell_frames = {}
counter_labels = {}
percent_labels = {}
building_labels = {}

def reload_data() :    
    global last_timestamp_modification
    global data
    global y_data_healthy 
    global y_data_sick 
    global y_data_died 
    global y_data_burnt 
    global x_data
    global current_turn

    if os.path.exists('./evolution.json'):
        timestamp_modification = os.path.getmtime('./evolution.json')
    else :
        print("[ERROR] Cannot find the file evolution.json, please dont remove it !")
        exit()

    if timestamp_modification == last_timestamp_modification :
        return False

    last_timestamp_modification = timestamp_modification
    with open('./evolution.json', 'r') as file:
        data = json.load(file)

    current_turn = data["current_turn"]
    x_data.append(current_turn)
    y_data_healthy.append(data["info"]["nb_healthy_citizens"])
    y_data_sick.append(data["info"]["nb_sick_citizens"])
    y_data_died.append(data["info"]["nb_dead_citizens"])
    y_data_burnt.append(data["info"]["nb_burnt_bodies"])
    return True


def load_images():
    init_path= "./ui/resources/images/"
    images = {
        "Hospital": ImageTk.PhotoImage(Image.open(init_path + "hospital.png").resize((50, 50))),
        "FireStation": ImageTk.PhotoImage(Image.open(init_path + "fire-station.png").resize((50, 50))),
        "House": ImageTk.PhotoImage(Image.open(init_path + "house.png").resize((50, 50))),
        "EmptyLand": ImageTk.PhotoImage(Image.open(init_path + "tree.png").resize((50, 50))),
        "doctor": ImageTk.PhotoImage(Image.open(init_path + "doctor.png").resize((20, 20))),
        "firefighter": ImageTk.PhotoImage(Image.open(init_path + "firefighter.png").resize((20, 20))),
        "farmer": ImageTk.PhotoImage(Image.open(init_path + "farmer.png").resize((20, 20))),
        "journalist": ImageTk.PhotoImage(Image.open(init_path + "reporter.png").resize((20, 20))),
        "sick": ImageTk.PhotoImage(Image.open(init_path + "nausea.png").resize((20, 20))),
        "dead": ImageTk.PhotoImage(Image.open(init_path + "tombstone.png").resize((20, 20))),
    }
    return images

def get_percentage_color(percentage):
    if percentage < 30:
        return "green"
    elif percentage < 60:
        return "yellow"
    else:
        return "red"

def create_people_in_square(cell_frame, images, people_list):
    num_people = len(people_list)
    max_people_per_row = 4
    row_offset = 0.5     
    col_offset = 0.25    

    for i in range(num_people):
        person_type = people_list[i]
        person_image = images[person_type]

        row_position = i // max_people_per_row
        col_position = i % max_people_per_row

        relx = col_offset + (col_position * 0.2)
        rely = row_offset + (row_position * 0.2)

        person_label = tk.Label(cell_frame, image=person_image, borderwidth=0)
        
        person_label.place(relx=relx, rely=rely, anchor="center")

def create_grid_with_dynamic_images(parent, images):
    global data, cell_frames, counter_labels, percent_labels, building_labels
    
    cell_frames.clear()
    counter_labels.clear()
    percent_labels.clear()
    building_labels.clear()

    population = {}
    nb_citizens = data.get("nb_citizens", 0)
    for i in range(nb_citizens):
        citizen = data["citizens"][f"{i}"]
        if not citizen["is_burnt"]:
            posx = citizen["current_position"]["x"]
            posy = citizen["current_position"]["y"]

            if not citizen["is_alive"]:
                image_type = "dead"
            elif citizen["is_sick"]:
                image_type = "sick"
            elif citizen["type"] == "DOCTOR":
                image_type = "doctor"
            elif citizen["type"] == "FIREFIGHTER":
                image_type = "firefighter"
            elif citizen["type"] == "JOURNALIST":
                image_type = "journalist"
            else:
                image_type = "farmer"

            population.setdefault((posy, posx), []).append(image_type)

    nb_squares = len(data.get("squares", []))
    for i in range(nb_squares):
        square = data["squares"][f"{i}"]
        row = square["position"]["y"]
        col = square["position"]["x"]

        cell_frame = tk.Frame(parent, borderwidth=1, relief="solid")
        cell_frame.grid(row=row, column=col, sticky="nsew")
        cell_frames[(row, col)] = cell_frame

        max_capacity = square["max_capacity"]
        current_nb_citizens = square["current_nb_citizens"]
        counter_label = tk.Label(cell_frame, text=f"{current_nb_citizens}/{max_capacity}",
                                 fg="black", anchor="ne")
        counter_label.place(relx=0.98, rely=0.02, anchor="ne")
        counter_labels[(row, col)] = counter_label

        bld_type = square["type"]  
        bld_img = images[bld_type]
        bld_label = tk.Label(cell_frame, image=bld_img, anchor="w")
        bld_label.pack(side="top", anchor="w")
        building_labels[(row, col)] = bld_label

        percentage = round(square["contamination_level"] * 100, 2)
        color = get_percentage_color(percentage)
        percent_label = tk.Label(cell_frame, text=f"{percentage}%", bg=color, anchor="w")
        percent_label.pack(side="bottom", anchor="w")
        percent_labels[(row, col)] = percent_label

        list_people = population.get((row, col), [])
        create_people_in_square(cell_frame, images, list_people)

    for r in range(GRID_ROWS):
        parent.grid_rowconfigure(r, weight=1)
    for c in range(GRID_COLS):
        parent.grid_columnconfigure(c, weight=1)


def update_grid_aux(parent, images):
    global data, cell_frames, counter_labels, percent_labels, building_labels

    population = {}
    nb_citizens = data.get("nb_citizens", 0)
    for i in range(nb_citizens):
        citizen = data["citizens"][f"{i}"]
        if not citizen["is_burnt"]:
            posx = citizen["current_position"]["x"]
            posy = citizen["current_position"]["y"]
            if not citizen["is_alive"]:
                image_type = "dead"
            elif citizen["is_sick"]:
                image_type = "sick"
            elif citizen["type"] == "DOCTOR":
                image_type = "doctor"
            elif citizen["type"] == "FIREFIGHTER":
                image_type = "firefighter"
            elif citizen["type"] == "JOURNALIST":
                image_type = "journalist"
            else:
                image_type = "farmer"

            population.setdefault((posy, posx), []).append(image_type)

    nb_squares = len(data.get("squares", []))
    for i in range(nb_squares):
        square = data["squares"][f"{i}"]
        row = square["position"]["y"]
        col = square["position"]["x"]

        cell_frame = cell_frames.get((row, col), None)
        if not cell_frame:
            continue

        max_capacity = square["max_capacity"]
        current_nb_citizens = square["current_nb_citizens"]
        if (row, col) in counter_labels:
            counter_labels[(row, col)].config(text=f"{current_nb_citizens}/{max_capacity}")

        percentage = round(square["contamination_level"] * 100, 2)
        color = get_percentage_color(percentage)
        if (row, col) in percent_labels:
            percent_labels[(row, col)].config(text=f"{percentage}%", bg=color)

        for w in cell_frame.pack_slaves():
            if w not in (building_labels.get((row, col)), percent_labels.get((row, col))):
                w.destroy()

        for w in cell_frame.place_slaves():
            if w != counter_labels.get((row, col)):
                w.destroy()

        list_people = population.get((row, col), [])
        create_people_in_square(cell_frame, images, list_people)



def update_grid(parent, images, time):
    if current_turn >= max_nb_turn:
        return 
    reload_data()
    
    update_grid_aux(parent, images)  
    parent.after(time, update_grid, parent, images, time)  


def create_graph(parent) :
    global line_healthy
    global line_sick
    global line_died
    global line_burnt

    reload_data()

    fig, ax = plt.subplots(figsize=(12, 8))

    line_healthy, = ax.plot([], [], label="Healthy People", color="green")
    line_sick, = ax.plot([], [], label="Sick People", color="orange")
    line_died, = ax.plot([], [], label="Died People", color="red")
    line_burnt, = ax.plot([], [], label="Burnt People", color="purple")

    ax.set_xlim(0, max_nb_turn)
    ax.set_ylim(0, data["nb_citizens"] + 10)  
    ax.set_title("Population Dynamics Over Time")
    ax.set_xlabel("Turn")
    ax.set_ylabel("Number of People")
    ax.legend()
    return fig

def update_graph(frame):
    global max_nb_turn

    global line_healthy
    global line_sick
    global line_died
    global line_burnt

    global y_data_healthy 
    global y_data_sick 
    global y_data_died 
    global y_data_burnt 
    global x_data
    global current_turn

    if current_turn >= max_nb_turn:
        return  

    line_healthy.set_data(x_data, y_data_healthy)
    line_sick.set_data(x_data, y_data_sick)
    line_died.set_data(x_data, y_data_died)
    line_burnt.set_data(x_data, y_data_burnt)

    return line_healthy, line_sick, line_died, line_burnt


def show_grid():
    grid_frame.tkraise()

def show_graph():
    graph_frame.tkraise()

def on_closing():
    ani.event_source.stop()
    root.destroy()


if __name__ == '__main__' :

    GRID_ROWS = int(sys.argv[3])
    GRID_COLS = int(sys.argv[2])
    WINDOW_WIDTH = 1280
    WINDOW_HEIGHT = 860
    SECOND_TO_REFRESH = int(sys.argv[4]) * 1000 - 500

    root = tk.Tk()
    root.title("EPIDEMIC")

    root.geometry(f"{WINDOW_WIDTH}x{WINDOW_HEIGHT}")
    root.minsize(WINDOW_WIDTH, WINDOW_HEIGHT)
    root.resizable(True, True)

    top_bar = tk.Frame(root, height=100, bg="lightblue")
    top_bar.pack(side="top", fill="x")

    grid_button = tk.Button(top_bar, text="Grid", command=show_grid)
    grid_button.pack(side="left", padx=10, pady=10)

    graph_button = tk.Button(top_bar, text="Graph", command=show_graph)
    graph_button.pack(side="left", padx=10, pady=10)

    container = tk.Frame(root)
    container.pack(side="top", fill="both", expand=True)

    grid_frame = tk.Frame(container)
    graph_frame = tk.Frame(container, bg="white")

    for frame in (grid_frame, graph_frame):
        frame.place(relx=0, rely=0, relwidth=1, relheight=1)

    images = load_images()

    reload_data()

    create_grid_with_dynamic_images(grid_frame, images)
    fig = create_graph(graph_frame)


    canvas = FigureCanvasTkAgg(fig, master=graph_frame)
    canvas_widget = canvas.get_tk_widget()
    canvas_widget.grid(row=0, column=0, sticky="nsew")
    
    update_grid(grid_frame, images, SECOND_TO_REFRESH)
    ani = animation.FuncAnimation(fig, update_graph, frames=max_nb_turn, interval=SECOND_TO_REFRESH, blit=False)

    root.protocol("WM_DELETE_WINDOW", on_closing)

    show_grid()
    root.mainloop()