 # Special handling for Treeview
    style = ttk.Style()
    style.configure("Treeview", background=bg, fieldbackground=bg, foreground=fg)

def generate_bill():
    if not cart:
        messagebox.showwarning("Warning", "Cart is empty!")
        return

    name = name_var.get().strip()
    phone = phone_var.get().strip()
    email = email_var.get().strip()
    if not name or not phone:
        messagebox.showerror("Error", "Enter customer name and phone number.")
        return

    now = datetime.now()
    filename = f"Bill_{now.strftime('%Y%m%d_%H%M%S')}.pdf"
    filepath = os.path.join(os.getcwd(), filename)

    try:
        c = canvas.Canvas(filepath)
        y = 800
        c.setFont("Helvetica-Bold", 16)
        c.drawString(180, y, "🛍️ My Shop Billing System")
        y -= 30
        c.setFont("Helvetica", 12)
        c.drawString(50, y, f"Date: {now.strftime('%d-%m-%Y %H:%M:%S')}")
        y -= 20
        c.drawString(50, y, f"Customer: {name}")
        y -= 20
        c.drawString(50, y, f"Phone: {phone}")
        y -= 30
        c.drawString(50, y, "Items Purchased:")
        y -= 20

        subtotal = 0
        for item, qty in cart.items():
            price = products[item] * qty
            subtotal += price
            c.drawString(60, y, f"{item} x {qty} = {price} $")
            y -= 20

        gst = subtotal * 0.05
        try:
            discount = float(discount_var.get()) if discount_var.get() else 0
        except ValueError:
            discount = 0
        total = subtotal + gst - (subtotal * discount / 100)

        y -= 20
        c.drawString(50, y, f"Subtotal: {subtotal} $")
        y -= 20
        c.drawString(50, y, f"GST (5%): {round(gst, 2)} $")
        y -= 20
        c.drawString(50, y, f"Discount: {discount}%")
        y -= 20
        c.setFont("Helvetica-Bold", 14)
        c.drawString(50, y, f"Total: {round(total, 2)} $")
        c.save()

        bill_history.append(filename)
        show_bill_window(name, phone, subtotal, gst, discount, total, now.strftime('%d-%m-%Y %H:%M:%S'), filename, filepath, email)
    except Exception as e:
        messagebox.showerror("Error", f"Failed to generate PDF: {str(e)}")

def show_bill_window(name, phone, subtotal, gst, discount, total, datetime_str, filename, filepath, email):
    bill_win = tk.Toplevel(root)
    bill_win.title("Generated Bill")
    bill_win.geometry("420x550")

    bg_color = "#222" if dark_mode else "#f0f0f0"
    fg_color = "#fff" if dark_mode else "#000"

    bill_win.configure(bg=bg_color)

    tk.Label(bill_win, text="🧾 BILL RECEIPT", font=("Arial", 16, "bold"), bg=bg_color, fg=fg_color).pack(pady=10)
    tk.Label(bill_win, text=f"Customer: {name}", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"Phone: {phone}", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"Date: {datetime_str}", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text="---------------------------", bg=bg_color, fg=fg_color).pack()
    for item, qty in cart.items():
        tk.Label(bill_win, text=f"{item} x {qty} = {products[item]*qty} $", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text="---------------------------", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"Subtotal: {subtotal} $", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"GST (5%): {round(gst, 2)} $", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"Discount: {discount}%", bg=bg_color, fg=fg_color).pack()
    tk.Label(bill_win, text=f"Total: {round(total, 2)} $", font=("Arial", 14, "bold"), bg=bg_color, fg=fg_color).pack(pady=10)
    tk.Label(bill_win, text=f"Saved as PDF: {filename}", fg="green", bg=bg_color).pack(pady=5)

    tk.Button(bill_win, text="Open PDF", command=lambda: webbrowser.open(filepath)).pack(pady=2)
    if email:
        tk.Button(bill_win, text="Send Email", command=lambda: send_email(filepath, email)).pack(pady=2)

def send_email(filepath, to_email):
    try:
        msg = EmailMessage()
        msg['Subject'] = 'Your Bill Receipt'
        msg['From'] = 'your_email@example.com'  # Replace with your email
        msg['To'] = to_email
        msg.set_content("Thank you for shopping with us. Your bill is attached.")

        with open(filepath, 'rb') as f:
            file_data = f.read()
            msg.add_attachment(file_data, maintype='application', subtype='pdf', filename=os.path.basename(filepath))

        with smtplib.SMTP('smtp.gmail.com', 587) as smtp:
            smtp.starttls()
            smtp.login('your_email@example.com', 'your_password')  # Replace with your credentials
            smtp.send_message(msg)
        messagebox.showinfo("Success", "Email sent successfully!")
    except Exception as e:
        messagebox.showerror("Error", f"Failed to send email: {str(e)}")

def update_clock():
    now = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    clock_label.config(text=f"Date & Time: {now}")
    root.after(1000, update_clock)

def animate_logo():
    colors = ["#FF6B6B", "#4ECDC4", "#45B7D1", "#FFA07A", "#98D8C8"]
    current_color = random.choice(colors)
    header_label.config(fg=current_color)
    root.after(2000, animate_logo)

def show_welcome_message():
    messages = [
        "Welcome to MyShop!",
        "Happy Shopping!",
        "Best Prices Guaranteed!",
        "Daily Discounts Available!",
        "Quality Products!"
    ]
    welcome_label.config(text=random.choice(messages))
    root.after(3000, show_welcome_message)
