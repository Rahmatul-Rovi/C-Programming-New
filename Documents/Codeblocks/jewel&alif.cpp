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
