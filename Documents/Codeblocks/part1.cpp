import tkinter as tk
from tkinter import ttk, messagebox, filedialog
import datetime
import pyttsx3


class SkinCareAdvisor:
    def __init__(self, root):
        self.root = root
        self.root.title("💖 Smart Skin Health Care Advisor 💖")
        self.root.geometry("750x650")
        self.root.configure(bg="white")

        self.engine = pyttsx3.init()
        self.theme = "light"
        self.create_widgets()
        self.update_time()

    def create_widgets(self):
        # Title
        self.title_label = tk.Label(self.root, text="💆‍♀️ Smart Skin Health Care Advisor 💆‍♂️", font=("Arial", 20, "bold"), fg="deep pink", bg="white")
        self.title_label.pack(pady=10)

        # Time
        self.time_label = tk.Label(self.root, font=("Arial", 12), bg="white", fg="black")
        self.time_label.pack()

        # Form Frame
        self.form_frame = tk.Frame(self.root, bg="white")
        self.form_frame.pack(pady=20)

        # Questions
        labels = [
            "1. Is your skin oily?",
            "2. Do you feel dryness after washing your face?",
            "3. Do you have acne or pimples?",
            "4. Is your skin sensitive to products?"
        ]
        self.answers = []

        for i, text in enumerate(labels):
            label = ttk.Label(self.form_frame, text=text, font=("Arial", 12))
            label.grid(row=i, column=0, sticky="w", pady=5)
            combo = ttk.Combobox(self.form_frame, values=["Yes", "No"])
            combo.grid(row=i, column=1)
            self.answers.append(combo)
