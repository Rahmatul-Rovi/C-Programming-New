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

        # Buttons
        self.button_frame = tk.Frame(self.root, bg="white")
        self.button_frame.pack(pady=10)

        self.analyze_btn = tk.Button(self.button_frame, text="🔍 Analyze", font=("Arial", 12), bg="light green", command=self.analyze)
        self.analyze_btn.grid(row=0, column=0, padx=5)

        self.save_btn = tk.Button(self.button_frame, text="💾 Save Report", font=("Arial", 12), bg="gold", command=self.save_report)
        self.save_btn.grid(row=0, column=1, padx=5)

        self.voice_btn = tk.Button(self.button_frame, text="🔊 Speak", font=("Arial", 12), bg="light blue", command=self.speak_advice)
        self.voice_btn.grid(row=0, column=2, padx=5)

        self.reset_btn = tk.Button(self.button_frame, text="🔄 Reset", font=("Arial", 12), bg="orange", command=self.reset)
        self.reset_btn.grid(row=0, column=3, padx=5)

        self.theme_btn = tk.Button(self.button_frame, text="🌓 Theme", font=("Arial", 12), bg="violet", command=self.switch_theme)
        self.theme_btn.grid(row=0, column=4, padx=5)

        self.exit_btn = tk.Button(self.button_frame, text="❌ Exit", font=("Arial", 12), bg="red", fg="white", command=self.root.quit)
        self.exit_btn.grid(row=0, column=5, padx=5)

        # Output
        self.output_text = tk.Text(self.root, height=14, width=85, font=("Arial", 12))
        self.output_text.pack(pady=10)

    def update_time(self):
        now = datetime.datetime.now()
        self.time_label.config(text="📅 " + now.strftime("%Y-%m-%d") + "   🕒 " + now.strftime("%H:%M:%S"))
        self.root.after(1000, self.update_time)

    def analyze(self):
        a = [x.get() for x in self.answers]
        if "" in a:
            messagebox.showwarning("Warning", "Please answer all questions.")
            return

        oily, dry, acne, sensitive = a
        result = "🌟 SKIN ANALYSIS RESULT 🌟\n\n"

        # Skin Type
        if oily == "Yes" and dry == "No":
            result += "• Skin Type: Oily\n• Use gel-based products and avoid heavy creams.\n"
        elif dry == "Yes" and oily == "No":
            result += "• Skin Type: Dry\n• Use moisturizing creams and avoid alcohol-based products.\n"
        elif sensitive == "Yes":
            result += "• Skin Type: Sensitive\n• Use fragrance-free and hypoallergenic products.\n"
        else:
            result += "• Skin Type: Normal/Combination\n• Maintain a balanced skincare routine.\n"

        # Issues
        if acne == "Yes":
            result += "\n🧴 Acne Care Tips:\n• Use products with salicylic acid or tea tree oil.\n• Avoid touching your face frequently.\n"

        if dry == "Yes":
            result += "\n💧 Dryness Tips:\n• Use gentle, non-foaming cleansers.\n• Apply moisturizer twice daily.\n"

        if sensitive == "Yes":
            result += "\n🚫 Sensitivity Tips:\n• Avoid strong fragrances and dyes.\n• Do patch tests before trying new products.\n"

        # Routine
        result += "\n🗓️ Daily Routine:\n• Morning: Cleanser → Toner → Moisturizer → Sunscreen\n• Night: Cleanser → Serum → Night Cream"

        # Product Suggestions
        result += "\n\n🛍️ Recommended (General):\n• Cleanser: Gentle Face Wash\n• Moisturizer: Aloe Vera Cream\n• Sunscreen: SPF 30+"

        self.output_text.delete("1.0", tk.END)
        self.output_text.insert(tk.END, result)

        # Store for speech and saving
        self.last_advice = result

    def speak_advice(self):
        try:
            self.engine.say(self.output_text.get("1.0", tk.END))
            self.engine.runAndWait()
        except:
            messagebox.showerror("Error", "Unable to speak advice.")

    def save_report(self):
        advice = self.output_text.get("1.0", tk.END)
        if not advice.strip():
            messagebox.showwarning("Warning", "No advice to save.")
            return

        file_path = filedialog.asksaveasfilename(defaultextension=".txt", filetypes=[("Text files", "*.txt")])
        if file_path:
            with open(file_path, "w") as file:
                file.write(advice)
            messagebox.showinfo("Saved", "Report saved successfully!")

    def reset(self):
        for ans in self.answers:
            ans.set("")
        self.output_text.delete("1.0", tk.END)

    def switch_theme(self):
        if self.theme == "light":
            self.root.configure(bg="black")
            self.form_frame.configure(bg="black")
            self.button_frame.configure(bg="black")
            self.title_label.configure(bg="black", fg="white")
            self.time_label.configure(bg="black", fg="white")
            self.output_text.configure(bg="gray15", fg="white", insertbackground="white")
            self.theme = "dark"
        else:
            self.root.configure(bg="white")
            self.form_frame.configure(bg="white")
            self.button_frame.configure(bg="white")
            self.title_label.configure(bg="white", fg="deep pink")
            self.time_label.configure(bg="white", fg="black")
            self.output_text.configure(bg="white", fg="black", insertbackground="black")
            self.theme = "light"

# Run the App
if __name__ == "__main__":
    root = tk.Tk()
    app = SkinCareAdvisor(root)
    root.mainloop()

