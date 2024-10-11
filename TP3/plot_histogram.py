import pandas as pd
import matplotlib.pyplot as plt

# Read CSV file
csv_file = 'histogram_equalized.csv' 
df = pd.read_csv(csv_file)

# Plotting
df.plot(x='Index', y='Value', kind='line')  
plt.title('Initial histogram')  
plt.xlabel('value')  
plt.ylabel('density')  
plt.grid(True)  

# Show plot
plt.show()
