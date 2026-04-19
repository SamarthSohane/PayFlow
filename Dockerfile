FROM ubuntu:22.04

# Install Apache and g++
RUN apt-get update && apt-get install -y \
    apache2 \
    g++ \
    && rm -rf /var/lib/apt/lists/*

# Enable CGI module
RUN a2enmod cgi

WORKDIR /var/www/html

# Copy project files
COPY . .

# Create data directory with full permissions
RUN mkdir -p /var/www/html/cgi-bin/data && \
    touch /var/www/html/cgi-bin/data/users.txt && \
    touch /var/www/html/cgi-bin/data/transactions.txt && \
    chmod 777 /var/www/html/cgi-bin/data && \
    chmod 666 /var/www/html/cgi-bin/data/users.txt && \
    chmod 666 /var/www/html/cgi-bin/data/transactions.txt

# Fix paypal.h – replace ANY path (relative or absolute) with correct Docker path
RUN python3 -c "
import re
with open('paypal.h', 'r') as f:
    content = f.read()
content = re.sub(
    r'static const string USERS_FILE = \"[^\"]+\";',
    'static const string USERS_FILE = \"/var/www/html/cgi-bin/data/users.txt\";',
    content
)
content = re.sub(
    r'static const string TRANS_FILE = \"[^\"]+\";',
    'static const string TRANS_FILE = \"/var/www/html/cgi-bin/data/transactions.txt\";',
    content
)
with open('paypal.h', 'w') as f:
    f.write(content)
print('paypal.h paths fixed')
"

# Fix CGI URL in all HTML files – works regardless of current value
RUN python3 -c "
import re
files = ['register.html', 'dashboard.html', 'users.html', 'transactions.html']
for fname in files:
    with open(fname, 'r') as f:
        content = f.read()
    content = re.sub(r\"const CGI = '[^']*';\", \"const CGI = '/cgi-bin';\", content)
    with open(fname, 'w') as f:
        f.write(content)
    print(f'Fixed: {fname}')
"

# Compile all C++ CGI endpoints
RUN g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/create_user.cgi      cgi-bin/create_user.cpp && \
    g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/add_money.cgi        cgi-bin/add_money.cpp   && \
    g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/send_money.cgi       cgi-bin/send_money.cpp  && \
    g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/get_users.cgi        cgi-bin/get_users.cpp   && \
    g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/get_transactions.cgi cgi-bin/get_transactions.cpp && \
    g++ -std=c++17 -O2 -I/var/www/html -o cgi-bin/delete_user.cgi        cgi-bin/delete_user.cpp

# Make CGI executables
RUN chmod +x cgi-bin/*.cgi

# Set Apache ownership
RUN chown -R www-data:www-data /var/www/html

# Configure Apache with CGI support
RUN echo '<VirtualHost *:80>\n\
    DocumentRoot /var/www/html\n\
    ScriptAlias /cgi-bin/ /var/www/html/cgi-bin/\n\
    <Directory "/var/www/html/cgi-bin">\n\
        AllowOverride None\n\
        Options +ExecCGI\n\
        AddHandler cgi-script .cgi\n\
        Require all granted\n\
    </Directory>\n\
    <Directory "/var/www/html">\n\
        Options Indexes FollowSymLinks\n\
        AllowOverride None\n\
        Require all granted\n\
        DirectoryIndex index.html\n\
    </Directory>\n\
    ErrorLog ${APACHE_LOG_DIR}/error.log\n\
    CustomLog ${APACHE_LOG_DIR}/access.log combined\n\
</VirtualHost>' > /etc/apache2/sites-available/000-default.conf

EXPOSE 80

CMD ["apache2ctl", "-D", "FOREGROUND"]
