import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, FancyArrowPatch
plt.rcParams['font.family']='DejaVu Sans'
fig,ax=plt.subplots(figsize=(12,6.2)); ax.set_xlim(0,112); ax.set_ylim(0,62); ax.axis('off')
def box(x,y,w,h,t,fc,ec,fs=12,bold=False):
    ax.add_patch(FancyBboxPatch((x,y),w,h,boxstyle='round,pad=0.4,rounding_size=1.5',fc=fc,ec=ec,lw=1.8))
    ax.text(x+w/2,y+h/2,t,ha='center',va='center',fontsize=fs,weight='bold' if bold else 'normal')
ax.add_patch(FancyBboxPatch((2,6),58,52,boxstyle='round,pad=0.4,rounding_size=2',fc='#f4f8fc',ec='#1f4e79',lw=2,ls='--'))
ax.text(31,55,'Raspberry Pi',ha='center',fontsize=13,weight='bold',color='#1f4e79')
box(6,43,50,8,'Chương trình phát hiện (tài khoản safecam_pi)','#e2f0d9','#548235',11.5)
box(6,23,50,10,'Broker Mosquitto\ncổng 1883, mạng nội bộ','#dbe9f6','#1f4e79',13,True)
box(6,8,50,10,'Tắt kết nối ẩn danh\nFile mật khẩu cho 3 tài khoản\nFile phân quyền ACL theo topic','#ffffff','#7f7f7f',10.5)
ax.plot([31,31],[18.4,22.6],color='#7f7f7f',lw=1.5,ls=':')
def arr(p1,p2,c):
    ax.add_patch(FancyArrowPatch(p1,p2,arrowstyle='<->',mutation_scale=16,lw=1.8,color=c))
arr((31,42.6),(31,33.4),'#385723')
ax.text(32.5,38,'ghi safecam/cam01/#\nđọc safecam/alarm01/#',va='center',fontsize=10,color='#385723')
box(74,38,34,11,'Trạm cảnh báo ESP32\ntài khoản safecam_esp32','#fff2cc','#bf9000',11)
box(74,13,34,11,'Laptop (MQTTX), chỉ khi thử\ntài khoản safecam_dev','#ededed','#7f7f7f',11)
arr((56.5,31),(73.5,43.5),'#7f6000')
ax.text(64.5,41.5,'ghi safecam/alarm01/#\nđọc safecam/cam01/#',ha='center',fontsize=10,color='#7f6000',bbox=dict(fc='white',ec='none',pad=0.5))
arr((56.5,25),(73.5,18.5),'#595959')
ax.text(64.5,17,'đọc, ghi\nsafecam/#',ha='center',fontsize=10,color='#595959',bbox=dict(fc='white',ec='none',pad=0.5))
ax.text(56,1.5,'Client không có tài khoản hợp lệ bị broker từ chối; mỗi tài khoản chỉ ghi, đọc được các topic ghi cạnh mũi tên.',ha='center',fontsize=10,style='italic')
plt.savefig('hinh/h2_broker_acl.png',dpi=170,bbox_inches='tight')
