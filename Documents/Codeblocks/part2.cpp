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
