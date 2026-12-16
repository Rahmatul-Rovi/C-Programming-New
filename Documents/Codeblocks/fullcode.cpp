import tkinter as tk
from tkinter import ttk, messagebox
from datetime import datetime
from reportlab.pdfgen import canvas
import os
import smtplib
from email.message import EmailMessage
import webbrowser
import random

# ----- Product list with prices -----
products = {
    "Apple": 50, "Banana": 20, "Orange": 30, "Milk": 80, "Bread": 40,
    "Eggs": 15, "Rice": 60, "Sugar": 45, "Onion": 25, "Chips": 10,
    "Biscuits": 20, "Noodles": 120
}

cart = {}
bill_history = []
dark_mode = False

# ---------- Business Logic Functions ----------
def add_to_cart():
    product = product_var.get()
    quantity = quantity_var.get()
    if product and quantity.isdigit():
        quantity = int(quantity)
        if product in cart:
            cart[product] += quantity
        else:
            cart[product] = quantity
        update_cart()
        quantity_var.set("")
    else:
        messagebox.showerror("Error", "Please select a product and enter a valid quantity.")

def update_cart():
    cart_list.delete(*cart_list.get_children())
    for item, qty in cart.items():
        price = products[item] * qty
        cart_list.insert('', 'end', values=(item, qty, f"{price} $"))
    calculate_total()

def calculate_total():
    subtotal = sum(products[item] * qty for item, qty in cart.items())
    gst = subtotal * 0.05
    try:
        discount = float(discount_var.get()) if discount_var.get() else 0
    except ValueError:
        discount = 0
        discount_var.set("0")
    total = subtotal + gst - (subtotal * discount / 100)
    total_label.config(text=f"Total: {round(total, 2)} $ (incl. 5% GST)")

def remove_item():
    selected = cart_list.selection()
    if selected:
        item = cart_list.item(selected[0])['values'][0]
        if item in cart:
            del cart[item]
            update_cart()
    else:
        messagebox.showwarning("Warning", "Select an item to remove.")

def clear_cart():
    cart.clear()
    update_cart()

def toggle_theme():
    global dark_mode
    dark_mode = not dark_mode
    bg = "#222" if dark_mode else "#f0f0f0"
    fg = "#fff" if dark_mode else "#000"
    root.configure(bg="#ADD8E6")
    for widget in root.winfo_children():
        try:
            widget.configure(bg=bg, fg=fg)
        except:
            pass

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

# ---------- GUI Setup ----------
root = tk.Tk()
root.title("Billing System")
root.geometry("600x800")
root.configure(bg="#B3E5FC")

# Clock
clock_label = tk.Label(root, font=('Arial', 10), bg="#f0f0f0")
clock_label.pack(pady=5)

# Header
header_label = tk.Label(root, text="🛒 Welcome to My Shop", font=("Arial", 18, "bold"), bg="#f0f0f0")
header_label.pack(pady=10)

# Welcome message
welcome_label = tk.Label(root, text="", font=("Arial", 12), bg="#f0f0f0")
welcome_label.pack()

# Customer Info Frame
info_frame = tk.Frame(root, bg="#f0f0f0")
info_frame.pack(pady=5)

tk.Label(info_frame, text="Customer Name:", bg="#f0f0f0").grid(row=0, column=0, sticky="e")
name_var = tk.StringVar()
tk.Entry(info_frame, textvariable=name_var).grid(row=0, column=1)

tk.Label(info_frame, text="Customer Phone:", bg="#f0f0f0").grid(row=1, column=0, sticky="e")
phone_var = tk.StringVar()
tk.Entry(info_frame, textvariable=phone_var).grid(row=1, column=1)

tk.Label(info_frame, text="Customer Email:", bg="#f0f0f0").grid(row=2, column=0, sticky="e")
email_var = tk.StringVar()
tk.Entry(info_frame, textvariable=email_var).grid(row=2, column=1)

# Product Selection Frame
product_frame = tk.Frame(root, bg="#f0f0f0")
product_frame.pack(pady=10)

tk.Label(product_frame, text="Select Product:", bg="#f0f0f0").grid(row=0, column=0)
product_var = tk.StringVar()
product_menu = ttk.Combobox(product_frame, textvariable=product_var, values=list(products.keys()), state='readonly')
product_menu.grid(row=0, column=1)

tk.Label(product_frame, text="Quantity:", bg="#f0f0f0").grid(row=1, column=0)
quantity_var = tk.StringVar()
tk.Entry(product_frame, textvariable=quantity_var).grid(row=1, column=1)

tk.Button(product_frame, text="Add to Cart", command=add_to_cart, bg="#4CAF50", fg="white").grid(row=2, columnspan=2, pady=5)

# Cart Table
columns = ("Product", "Quantity", "Price")
cart_list = ttk.Treeview(root, columns=columns, show='headings', height=8)
for col in columns:
    cart_list.heading(col, text=col)
    cart_list.column(col, anchor="center", width=150)
cart_list.pack(pady=10)


# Cart Buttons Frame
cart_buttons_frame = tk.Frame(root, bg="#f0f0f0")
cart_buttons_frame.pack()

tk.Button(cart_buttons_frame, text="Remove Item", command=remove_item, bg="orange").grid(row=0, column=0, padx=5)
tk.Button(cart_buttons_frame, text="Clear Cart", command=clear_cart, bg="red", fg="white").grid(row=0, column=1, padx=5)

# Discount & Total
discount_frame = tk.Frame(root, bg="#f0f0f0")
discount_frame.pack(pady=5)

tk.Label(discount_frame, text="Discount (%):", bg="#f0f0f0").grid(row=0, column=0)
discount_var = tk.StringVar()
tk.Entry(discount_frame, textvariable=discount_var, width=10).grid(row=0, column=1)

total_label = tk.Label(root, text="Total: 0 $", font=("Arial", 12, "bold"), bg="#f0f0f0")
total_label.pack(pady=10)

# Action Buttons Frame
action_frame = tk.Frame(root, bg="#f0f0f0")
action_frame.pack(pady=10)

tk.Button(action_frame, text="Generate Bill", command=generate_bill, bg="blue", fg="white").grid(row=0, column=0, padx=5)
tk.Button(action_frame, text="Toggle Theme", command=toggle_theme).grid(row=0, column=1, padx=5)
tk.Button(action_frame, text="Exit", command=root.quit, bg="black", fg="white").grid(row=0, column=2, padx=5)

# Start animations
update_clock()
animate_logo()
show_welcome_message()

root.mainloop()
