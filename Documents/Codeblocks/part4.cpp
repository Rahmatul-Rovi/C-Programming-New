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
