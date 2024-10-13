import pandas as pd
import matplotlib.pyplot as plt

# Read CSV file
name='histogram'
csv_file = f'{name}.csv' 
df = pd.read_csv(csv_file)

# Plotting
df.plot(x='Index', y='Value', kind='bar')  
plt.title(name)  
plt.xlabel('value')  
plt.ylabel('density')  


name='histogram_equalized'
csv_file = f'{name}.csv' 
df = pd.read_csv(csv_file)

# Plotting
df.plot(x='Index', y='Value', kind='bar')  
plt.title(name)  
plt.xlabel('value')  
plt.ylabel('density')  

name='histogram_stretched'
csv_file = f'{name}.csv' 
df = pd.read_csv(csv_file)

# Plotting
df.plot(x='Index', y='Value', kind='bar')  
plt.title(name)  
plt.xlabel('value')  
plt.ylabel('density')  

# Show plot
plt.show()
