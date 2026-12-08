// C++11 core: fixed arrays, structures, functions and validation.
// Freestanding build allows the same logic to run in WebAssembly.
struct Food { int id, category, price, available; char name[80]; };
struct Customer { char name[80], user[40], pass[80]; };
struct Order { int id, customer, count, total; Food items[40]; int qty[40]; };
static Food foods[100]; static Customer users[100]; static Order orders[100];
static int nf,nu,no,cart[100],session=-1,admin=0,attempts=0; static char input[256];
static int len(const char*s){int n=0;while(s[n])++n;return n;}
static void cp(char*d,const char*s,int n){int i=0;while(i<n-1&&s[i]){d[i]=s[i];++i;}d[i]=0;}
static bool eq(const char*a,const char*b){while(*a&&*a==*b){++a;++b;}return *a==*b;}
static bool valid(const char*s,int n){int l=len(s);if(!l||l>=n)return false;for(int i=0;i<l;i++)if(s[i]>32)return true;return false;}
#define API extern "C" __attribute__((visibility("default")))
API char* buffer(){return input;}
API int foodCount(){return nf;} API int userCount(){return nu;} API int orderCount(){return no;} API int current(){return session;} API int isAdmin(){return admin;}
API int foodId(int i){return foods[i].id;} API int foodCat(int i){return foods[i].category;} API int foodPrice(int i){return foods[i].price;} API int foodAvailable(int i){return foods[i].available;} API const char* foodName(int i){return foods[i].name;}
API const char* userName(int i){return users[i].name;} API const char* userLogin(int i){return users[i].user;} API const char* userPass(int i){return users[i].pass;}
API int addFood(int id,int cat,int price,int available){if(nf>=100||id<=0||cat<0||cat>4||price<=0||price>100000||!valid(input,80))return 0;for(int i=0;i<nf;i++)if(foods[i].id==id)return 0;Food &f=foods[nf++];f.id=id;f.category=cat;f.price=price;f.available=!!available;cp(f.name,input,80);return 1;}
API int editFood(int i,int cat,int price,int available){if(!admin||i<0||i>=nf||cat<0||cat>4||price<=0||price>100000||!valid(input,80))return 0;foods[i].category=cat;foods[i].price=price;foods[i].available=!!available;cp(foods[i].name,input,80);if(!available)cart[i]=0;return 1;}
API int removeFood(int i){if(!admin||i<0||i>=nf)return 0;for(int j=i;j<nf-1;j++){foods[j]=foods[j+1];cart[j]=cart[j+1];}cart[--nf]=0;return 1;}
// Input contains three null-terminated fields at offsets 0,80,120.
API int signup(){if(nu>=100||!valid(input,80)||!valid(input+80,40)||!valid(input+120,80))return 0;for(int i=0;i<nu;i++)if(eq(users[i].user,input+80))return 0;cp(users[nu].name,input,80);cp(users[nu].user,input+80,40);cp(users[nu].pass,input+120,80);session=nu++;admin=0;return 1;}
API int login(){for(int i=0;i<nu;i++)if(eq(users[i].user,input)&&eq(users[i].pass,input+80)){session=i;admin=0;return 1;}return 0;}
API int adminLogin(){if(attempts>=3)return -1;if(eq(input,"admin")&&eq(input+80,"FoodHub123")){admin=1;session=-1;attempts=0;return 1;}return ++attempts>=3?-1:0;}
API void logout(){session=-1;admin=0;for(int i=0;i<100;i++)cart[i]=0;}
API int cartQty(int i){return cart[i];} API int setQty(int i,int q){if(i<0||i>=nf||q<0||q>99||(!foods[i].available&&q))return 0;cart[i]=q;return 1;}
API int total(){int t=0;for(int i=0;i<nf;i++)t+=cart[i]*foods[i].price;return t;}
API int checkout(){if(session<0||no>=100||!total())return 0;int count=0;for(int i=0;i<nf;i++)if(cart[i]){if(!foods[i].available||++count>40)return 0;}Order &o=orders[no];o.id=no+1001;o.customer=session;o.count=0;o.total=total();for(int i=0;i<nf;i++)if(cart[i]){o.items[o.count]=foods[i];o.qty[o.count++]=cart[i];cart[i]=0;}no++;return o.id;}
API int orderId(int i){return orders[i].id;} API int orderUser(int i){return orders[i].customer;} API int orderTotal(int i){return orders[i].total;} API int orderLines(int i){return orders[i].count;} API const char* lineName(int i,int j){return orders[i].items[j].name;} API int linePrice(int i,int j){return orders[i].items[j].price;} API int lineQty(int i,int j){return orders[i].qty[j];}
API int restoreOrder(int id,int user){if(no>=100||user<0||user>=nu)return -1;Order&o=orders[no];o.id=id;o.customer=user;o.count=0;o.total=0;return no++;}
API void restoreLine(int i,int price,int qty){if(i<0||i>=no||orders[i].count>=40||price<=0||price>100000||qty<1||qty>99)return;Order&o=orders[i];int j=o.count++;cp(o.items[j].name,input,80);o.items[j].price=price;o.qty[j]=qty;o.total+=price*qty;}
// Compiler-generated structure copies use this freestanding implementation.
extern "C" void* memcpy(void*d,const void*s,unsigned long n){char*a=(char*)d;const char*b=(const char*)s;for(unsigned long i=0;i<n;i++)a[i]=b[i];return d;}
