package com.novafootball.game;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import java.util.Locale;

/** NOVA FOOTBALL touch-playable 2D prototype. */
public class GameView extends SurfaceView implements SurfaceHolder.Callback, Runnable {
    private final SurfaceHolder holder;
    private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
    private Thread loop;
    private volatile boolean running;
    private long last, started, lastShot;
    private float scale=1, ox, oy, joyX, joyY, knobX=112, knobY=590;
    private boolean shoot, finished;
    private float px=300, py=360, bx=640, by=360, bvx, bvy;
    private final float[] rx={930,850,850,730}, ry={360,210,510,440};
    private int home, away;
    public GameView(Context c){super(c);holder=getHolder();holder.addCallback(this);setFocusable(true);started=System.currentTimeMillis();}
    @Override public void surfaceCreated(SurfaceHolder h){resume();}
    @Override public void surfaceChanged(SurfaceHolder h,int f,int w,int he){scale=Math.min(w/1280f,he/720f);ox=(w-1280*scale)/2;oy=(he-720*scale)/2;}
    @Override public void surfaceDestroyed(SurfaceHolder h){pause();}
    public void pause(){running=false;if(loop!=null){try{loop.join(700);}catch(InterruptedException ignored){}loop=null;}}
    public void resume(){if(!running){running=true;loop=new Thread(this,"NOVA-Loop");loop.start();}}
    @Override public void run(){while(running){if(!holder.getSurface().isValid())continue;long n=System.nanoTime();float dt=last==0?.016f:Math.min(.035f,(n-last)/1e9f);last=n;update(dt);Canvas c=holder.lockCanvas();if(c!=null){try{drawGame(c);}finally{holder.unlockCanvasAndPost(c);}}}}
    private float clamp(float v,float a,float b){return Math.max(a,Math.min(b,v));}
    private void update(float d){if(finished)return;if((System.currentTimeMillis()-started)/1000>=180){finished=true;return;}
        px=clamp(px+joyX*250*d,45,1235);py=clamp(py+joyY*250*d,65,655);
        for(int i=0;i<rx.length;i++){float tx=bx+15,ty=by+(i-1.5f)*60,dx=tx-rx[i],dy=ty-ry[i],len=(float)Math.hypot(dx,dy);if(len>2){rx[i]+=dx/len*Math.min(140*d,len);ry[i]+=dy/len*Math.min(140*d,len);}}
        float dx=bx-px,dy=by-py,dist=(float)Math.hypot(dx,dy);if(dist<34){bx=px+(dist==0?1:dx/dist)*34;by=py+(dist==0?0:dy/dist)*34;bvx+=dx*1.8f;bvy+=dy*1.8f;}
        for(int i=0;i<rx.length;i++){dx=bx-rx[i];dy=by-ry[i];dist=(float)Math.hypot(dx,dy);if(dist<28){bvx+=dx*1.2f;bvy+=dy*1.2f;}}
        bx+=bvx*d;by+=bvy*d;float friction=(float)Math.pow(.985,d*60);bvx*=friction;bvy*=friction;
        if(by<50||by>670)bvy=-bvy*.7f;by=clamp(by,50,670);
        if(bx<20&&by>290&&by<430){away++;resetBall();}else if(bx>1260&&by>290&&by<430){home++;resetBall();}else if(bx<25||bx>1255)bvx=-bvx*.7f;
        if(shoot&&dist<110&&System.currentTimeMillis()-lastShot>450){float l=Math.max(1,dist);bvx+=dx/l*400+260;bvy+=dy/l*400;lastShot=System.currentTimeMillis();}
    }
    private void resetBall(){bx=640;by=360;bvx=bvy=0;}
    private void drawGame(Canvas real){real.save();real.translate(ox,oy);real.scale(scale,scale);Canvas c=real;c.drawColor(0xff07130f);
        for(int i=0;i<10;i++){p.setColor(i%2==0?0xff187447:0xff176b41);c.drawRect(i*128,0,(i+1)*128,720,p);}
        p.setColor(0xffeaf4e9);p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(4);c.drawRect(28,28,1252,692,p);c.drawLine(640,28,640,692,p);c.drawCircle(640,360,95,p);c.drawRect(28,225,190,495,p);c.drawRect(1090,225,1252,495,p);c.drawRect(0,300,28,420,p);c.drawRect(1252,300,1280,420,p);p.setStyle(Paint.Style.FILL);
        p.setColor(0xdd07130f);c.drawRoundRect(new RectF(460,10,820,88),18,18,p);p.setColor(0xfff6c945);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(21);c.drawText("NOVA FOOTBALL",640,38,p);p.setColor(-1);p.setTextSize(32);c.drawText(home+"  -  "+away,640,74,p);
        long sec=Math.max(0,180-(System.currentTimeMillis()-started)/1000);p.setTextAlign(Paint.Align.LEFT);p.setTextSize(22);c.drawText(String.format(Locale.US,"%02d:%02d",sec/60,sec%60),45,65,p);
        drawPlayers(c,rx,ry,0xffdf3e46);float[] ux={px,430,430,560},uy={py,210,510,300};drawPlayers(c,ux,uy,0xff1b75e5);
        p.setColor(-1);c.drawCircle(bx,by,10,p);p.setColor(0xff222222);c.drawCircle(bx,by,3,p);
        p.setColor(0x55ffffff);c.drawCircle(112,590,72,p);p.setColor(0xccffffff);c.drawCircle(knobX,knobY,29,p);p.setColor(0xfff6c945);c.drawCircle(1120,590,66,p);p.setColor(0xff102016);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(22);c.drawText("SHOOT",1120,598,p);
        if(finished){p.setColor(0xee06110c);c.drawRect(0,0,1280,720,p);p.setColor(-1);p.setTextSize(54);c.drawText("FULL TIME",640,320,p);c.drawText(home+" - "+away,640,390,p);}
        real.restore();}
    private void drawPlayers(Canvas c,float[] xs,float[] ys,int color){for(int i=0;i<xs.length;i++){p.setColor(color);c.drawCircle(xs[i],ys[i],18,p);p.setColor(-1);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(12);c.drawText(i==0?"9":""+(i+6),xs[i],ys[i]+4,p);}}
    @Override public boolean onTouchEvent(MotionEvent e){float x=(e.getX()-ox)/scale,y=(e.getY()-oy)/scale;int a=e.getActionMasked();if(finished&&a==MotionEvent.ACTION_DOWN){home=away=0;finished=false;started=System.currentTimeMillis();resetBall();return true;}if(a==MotionEvent.ACTION_DOWN||a==MotionEvent.ACTION_MOVE){if(x<270&&y>440){float dx=x-112,dy=y-590,l=(float)Math.hypot(dx,dy),m=65;if(l>m){dx=dx/l*m;dy=dy/l*m;}knobX=112+dx;knobY=590+dy;joyX=dx/m;joyY=dy/m;}if(x>1000&&y>460)shoot=true;}else if(a==MotionEvent.ACTION_UP||a==MotionEvent.ACTION_CANCEL){joyX=joyY=0;knobX=112;knobY=590;shoot=false;}return true;}
}
