import numpy as np, matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.patches as mp
from PIL import Image
from ultralytics import YOLO
plt.rcParams['font.family']='DejaVu Sans'
BUS=r'C:\Users\Hoang Anh\AppData\Local\Programs\Python\Python313\Lib\site-packages\ultralytics\assets\bus.jpg'
img=np.array(Image.open(BUS).convert('RGB')); H,Wd=img.shape[:2]
COL={0:'#d62728',5:'#1f77b4'}; NAME={0:'người',5:'xe buýt'}
# Hình 1.4
det=YOLO(r'D:\Practice\DATN-Nhom017\yolo11n.pt')(BUS,verbose=False)[0]
seg=YOLO('tai/yolo11n-seg.pt')(BUS,verbose=False,retina_masks=True)[0]
fig,ax=plt.subplots(1,3,figsize=(13,6.2))
for a in ax: a.imshow(img); a.axis('off')
ax[0].set_title('(a) Phân loại ảnh',fontsize=15)
ax[0].text(20,60,'Nhãn của cả ảnh: "xe buýt"',fontsize=13,color='white',bbox=dict(fc='#1f77b4',ec='none',pad=5))
ax[1].set_title('(b) Phát hiện đối tượng',fontsize=15)
for b,c,s in zip(det.boxes.xyxy.numpy(),det.boxes.cls.numpy().astype(int),det.boxes.conf.numpy()):
    if c not in COL: continue
    x1,y1,x2,y2=b; ax[1].add_patch(mp.Rectangle((x1,y1),x2-x1,y2-y1,fill=False,ec=COL[c],lw=3))
    ax[1].text(x1+3,y1-8,'%s %.2f'%(NAME[c],s),fontsize=10,color='white',bbox=dict(fc=COL[c],ec='none',pad=1.5))
ax[2].set_title('(c) Phân đoạn',fontsize=15)
ov=np.zeros((H,Wd,4))
for m,c in zip(seg.masks.data.numpy(),seg.boxes.cls.numpy().astype(int)):
    if c not in COL: continue
    rgb=matplotlib.colors.to_rgb(COL[c]); ov[m>0.5]=(*rgb,0.55)
ax[2].imshow(ov)
ax[2].legend(handles=[mp.Patch(color=COL[0],label='người'),mp.Patch(color=COL[5],label='xe buýt')],loc='lower right',fontsize=12)
plt.tight_layout(); plt.savefig('hinh/h1_4_phan_doan.png',dpi=150,bbox_inches='tight'); plt.close()
# Hình NMS
m=YOLO(r'D:\Practice\DATN-Nhom017\yolo11n.pt')
raw=m(BUS,verbose=False,iou=0.97,conf=0.15,classes=[0])[0]
fin=m(BUS,verbose=False,iou=0.7,conf=0.25,classes=[0])[0]
fig,ax=plt.subplots(1,2,figsize=(11,7.5))
for a,r,t in ((ax[0],raw,'(a) Trước NMS: %d hộp'),(ax[1],fin,'(b) Sau NMS: %d hộp')):
    a.imshow(img); a.axis('off'); a.set_title(t%len(r.boxes),fontsize=15)
    for b,s in zip(r.boxes.xyxy.numpy(),r.boxes.conf.numpy()):
        x1,y1,x2,y2=b; a.add_patch(mp.Rectangle((x1,y1),x2-x1,y2-y1,fill=False,ec='#d62728',lw=1.2 if a is ax[0] else 3))
        if a is ax[1]: a.text(x1+3,y1-8,'%.2f'%s,fontsize=11,color='white',bbox=dict(fc='#d62728',ec='none',pad=1.5))
plt.tight_layout(); plt.savefig('hinh/h1_nms.png',dpi=150,bbox_inches='tight'); plt.close()
print('raw',len(raw.boxes),'fin',len(fin.boxes))
# Hình anchor box
b=fin.boxes.xyxy.numpy(); b=b[np.argmax((b[:,2]-b[:,0])*(b[:,3]-b[:,1]))]
cx,cy=(b[0]+b[2])/2,(b[1]+b[3])/2; g=Wd/13
fig,ax=plt.subplots(figsize=(7,8.6)); ax.imshow(img); ax.axis('off')
for i in range(14): ax.axvline(i*g,color='white',lw=0.6,alpha=0.7)
for j in range(int(H/g)+2): ax.axhline(j*g,color='white',lw=0.6,alpha=0.7)
ci,cj=int(cx//g),int(cy//g); ax.add_patch(mp.Rectangle((ci*g,cj*g),g,g,color='#ffd400',alpha=0.6))
ccx,ccy=(ci+.5)*g,(cj+.5)*g
for (w,h),c in zip(((2.2*g,2.2*g),(1.6*g,4.2*g),(4.2*g,1.6*g)),('#2ca02c','#ff7f0e','#9467bd')):
    ax.add_patch(mp.Rectangle((ccx-w/2,ccy-h/2),w,h,fill=False,ec=c,lw=2.5,ls='--'))
ax.add_patch(mp.Rectangle((b[0],b[1]),b[2]-b[0],b[3]-b[1],fill=False,ec='#d62728',lw=3))
ax.plot(ccx,ccy,'o',color='#ffd400',mec='k',ms=8); ax.set_xlim(0,Wd); ax.set_ylim(H,0)
ax.legend(handles=[mp.Patch(color='#ffd400',label='Ô lưới chứa tâm người'),
  mp.Patch(fill=False,ec='#2ca02c',ls='--',lw=2,label='Hộp neo vuông'),
  mp.Patch(fill=False,ec='#ff7f0e',ls='--',lw=2,label='Hộp neo đứng'),
  mp.Patch(fill=False,ec='#9467bd',ls='--',lw=2,label='Hộp neo nằm'),
  mp.Patch(fill=False,ec='#d62728',lw=2,label='Hộp dự đoán sau khi\nhiệu chỉnh hộp neo đứng')],loc='upper right',fontsize=10,framealpha=0.92)
plt.tight_layout(); plt.savefig('hinh/h1_anchor.png',dpi=150,bbox_inches='tight'); plt.close()
# hình Ultralytics: nền trắng
im=Image.open('tai/perf11.png').convert('RGBA'); bg=Image.new('RGBA',im.size,'white'); bg.alpha_composite(im); bg.convert('RGB').save('hinh/h1_yolo11_ultralytics.png')
