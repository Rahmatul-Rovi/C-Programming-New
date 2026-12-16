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
